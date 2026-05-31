#include <memory>
#include <sstream>

#include "CPNG.h"

const double CPNG::INCHES_PER_METER = 100.0 / 2.54;

CPNG::CPNG(const QRcode *qrcode_, const int size_)
{
   qrcode = qrcode_;
   size = size_;

   margin = 1;
   dpi = 72;
   fp = nullptr;
   png_ptr = nullptr;
   info_ptr = nullptr;

   fg_color[0] = 0;
   fg_color[1] = 0;
   fg_color[2] = 0;
   fg_color[3] = 255;

   bg_color[0] = 255;
   bg_color[1] = 255;
   bg_color[2] = 255;
   bg_color[3] = 255;

   errorMessage = L"";
}

CPNG::~CPNG()
{
}

std::wstring CPNG::getErrorMessage() const {
   return errorMessage;
}

bool CPNG::writePNG(const char *outfile)
{
   if (!initVars())
      return false;

   fp = fopen(outfile, "wb");
   if (fp == nullptr) {
      std::wstringstream ss;
      ss << L"An error occurred while opening the file " << outfile << +L".";
      errorMessage = ss.str();
      return false;
   }

   if (setjmp(png_jmpbuf(png_ptr))) {
      png_destroy_write_struct(&png_ptr, &info_ptr);
      errorMessage = L"Error saving image (setjmp(png_jmpbuf)).";
      fclose(fp);
      fp = nullptr;
      return false;
   }

   doWrite();
   freeVars();

   fclose(fp);
   fp = nullptr;
   return true;
}

static void user_write_data(png_structp png_ptr, png_bytep data, png_size_t length)
{
   std::vector<unsigned char> *output = reinterpret_cast<std::vector<unsigned char> *>(png_get_io_ptr(png_ptr));
   output->insert(output->end(), data, data + length);
}

/*
** It is not used but is needed in the png_set_write_fn function.
*/
static void user_flush_data(png_structp png_ptr)
{
}

bool CPNG::getPNG(std::vector<unsigned char> &output)
{
   if (!initVars())
      return false;

   if (setjmp(png_jmpbuf(png_ptr))) {
      png_destroy_write_struct(&png_ptr, &info_ptr);
      errorMessage = L"Erro ao gravar a imagem (setjmp(png_jmpbuf)).";
      return false;
   }

   png_set_write_fn(png_ptr, &output, user_write_data, user_flush_data);
   output.clear();

   doWrite();
   freeVars();
   return true;
}

void CPNG::doWrite()
{
   int realwidth = (qrcode->width + margin * 2) * size;

   std::unique_ptr<png_color[]> palette(new png_color[sizeof(png_color) * 2]);
   palette[0].red = fg_color[0];
   palette[0].green = fg_color[1];
   palette[0].blue = fg_color[2];
   palette[1].red = bg_color[0];
   palette[1].green = bg_color[1];
   palette[1].blue = bg_color[2];

   png_byte alpha_values[2]{};
   alpha_values[0] = fg_color[3];
   alpha_values[1] = bg_color[3];

   png_set_PLTE(png_ptr, info_ptr, palette.get(), 2);
   png_set_tRNS(png_ptr, info_ptr, alpha_values, 2, NULL);

   if (fp != nullptr)
      png_init_io(png_ptr, fp);

   png_set_IHDR(
      png_ptr, info_ptr,
      realwidth, realwidth,
      1,
      PNG_COLOR_TYPE_PALETTE,
      PNG_INTERLACE_NONE,
      PNG_COMPRESSION_TYPE_DEFAULT,
      PNG_FILTER_TYPE_DEFAULT);

   png_set_pHYs(
      png_ptr,
      info_ptr,
      (png_uint_32) (dpi * INCHES_PER_METER),
      (png_uint_32) (dpi * INCHES_PER_METER),
      PNG_RESOLUTION_METER);

   png_write_info(png_ptr, info_ptr);

   std::unique_ptr<unsigned char[]> row(new unsigned char[(realwidth + 7) / 8]);

   // Top margin
   memset(row.get(), 0xff, (realwidth + 7) / 8);
   for (int y = 0; y < margin * size; y++) {
      png_write_row(png_ptr, row.get());
   }

   // Data
   unsigned char *q;
   unsigned char *p = qrcode->data;
   for (int y = 0; y < qrcode->width; y++) {
      memset(row.get(), 0xff, (static_cast<size_t>(realwidth) + 7) / 8);
      q = row.get();
      q += margin * size / 8;
      int bit = 7 - (margin * size % 8);
      for (int x = 0; x < qrcode->width; x++) {
         for (int xx = 0; xx < size; xx++) {
            *q ^= (*p & 1) << bit;
            bit--;
            if (bit < 0) {
               q++;
               bit = 7;
            }
         }
         p++;
      }

      for (int yy = 0; yy < size; yy++) {
         png_write_row(png_ptr, row.get());
      }
   }

   // Bottom margin
   memset(row.get(), 0xff, (realwidth + 7) / 8);
   for (int y = 0; y < margin * size; y++) {
      png_write_row(png_ptr, row.get());
   }
}

bool CPNG::initVars()
{
   png_ptr = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
   if (png_ptr == nullptr) {
      errorMessage = L"Error calling png_create_write_struct method.";
      return false;
   }

   info_ptr = png_create_info_struct(png_ptr);
   if (info_ptr == nullptr) {
      errorMessage = L"Error calling png_create_info_struct method.";
      return false;
   }

   return true;
}

void CPNG::freeVars()
{
   png_write_end(png_ptr, info_ptr);
   png_destroy_write_struct(&png_ptr, &info_ptr);
}
