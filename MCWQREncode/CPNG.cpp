/*
** MCWQREncode - Omnis / QRCode Generation External Component
** Writes a QR Code as a PNG image (to a file or to memory)
*/

#include <cstdio>

#ifdef _WIN32
#include <windows.h>
#endif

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
}

CPNG::~CPNG()
{
   if (png_ptr != nullptr)
      png_destroy_write_struct(&png_ptr, &info_ptr);

   if (fp != nullptr)
      fclose(fp);
}

std::string CPNG::getErrorMessage() const
{
   return errorMessage;
}

/*
** libpng error handler: keeps the message and returns to the setjmp point
*/
void CPNG::onPngError(png_structp png_ptr, png_const_charp message)
{
   CPNG *self = static_cast<CPNG *>(png_get_error_ptr(png_ptr));
   if (self != nullptr && message != nullptr)
      self->pngError = message;

   png_longjmp(png_ptr, 1);
}

/*
** libpng warning handler: warnings are ignored
*/
void CPNG::onPngWarning(png_structp png_ptr, png_const_charp message)
{
}

/*
** Converts a file name to UTF-8, to be used in error messages
*/
static std::string fileNameToUtf8(const CPNG::FileName &fileName)
{
#ifdef _WIN32
   int len = WideCharToMultiByte(CP_UTF8, 0, fileName.c_str(), static_cast<int>(fileName.size()), nullptr, 0, nullptr, nullptr);
   if (len <= 0)
      return std::string();

   std::string result(len, '\0');
   WideCharToMultiByte(CP_UTF8, 0, fileName.c_str(), static_cast<int>(fileName.size()), &result[0], len, nullptr, nullptr);
   return result;
#else
   return fileName;
#endif
}

bool CPNG::writePNG(const FileName &outfile)
{
#ifdef _WIN32
   fp = _wfopen(outfile.c_str(), L"wb");
#else
   fp = fopen(outfile.c_str(), "wb");
#endif
   if (fp == nullptr) {
      errorMessage = "An error occurred while opening the file " + fileNameToUtf8(outfile) + ".";
      return false;
   }

   if (!initVars()) {
      fclose(fp);
      fp = nullptr;
      return false;
   }

   if (setjmp(png_jmpbuf(png_ptr))) {
      png_destroy_write_struct(&png_ptr, &info_ptr);
      errorMessage = "Error saving the image" + (pngError.empty() ? std::string(".") : ": " + pngError + ".");
      fclose(fp);
      fp = nullptr;

      // Removes the incomplete file
#ifdef _WIN32
      _wremove(outfile.c_str());
#else
      remove(outfile.c_str());
#endif
      return false;
   }

   png_init_io(png_ptr, fp);
   doWrite();
   freeVars();

   fclose(fp);
   fp = nullptr;
   return true;
}

/*
** Called by libpng (C code): C++ exceptions must not leave this function
*/
static void user_write_data(png_structp png_ptr, png_bytep data, png_size_t length)
{
   std::vector<unsigned char> *output = static_cast<std::vector<unsigned char> *>(png_get_io_ptr(png_ptr));
   bool failed = false;
   try {
      output->insert(output->end(), data, data + length);
   }
   catch (...) {
      failed = true;
   }

   // png_error does a longjmp, so it is called outside the catch block
   if (failed)
      png_error(png_ptr, "Not enough memory");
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

   output.clear();

   if (setjmp(png_jmpbuf(png_ptr))) {
      png_destroy_write_struct(&png_ptr, &info_ptr);
      errorMessage = "Error saving the image" + (pngError.empty() ? std::string(".") : ": " + pngError + ".");
      output.clear();
      return false;
   }

   png_set_write_fn(png_ptr, &output, user_write_data, user_flush_data);
   doWrite();
   freeVars();
   return true;
}

/*
** Writes the image. No local objects with destructors are used here,
** because libpng errors return to the setjmp point with longjmp.
*/
void CPNG::doWrite()
{
   int realwidth = (qrcode->width + margin * 2) * size;
   size_t rowBytes = (static_cast<size_t>(realwidth) + 7) / 8;

   png_color palette[2];
   palette[0].red = fg_color[0];
   palette[0].green = fg_color[1];
   palette[0].blue = fg_color[2];
   palette[1].red = bg_color[0];
   palette[1].green = bg_color[1];
   palette[1].blue = bg_color[2];

   png_byte alpha_values[2];
   alpha_values[0] = fg_color[3];
   alpha_values[1] = bg_color[3];

   png_set_PLTE(png_ptr, info_ptr, palette, 2);
   png_set_tRNS(png_ptr, info_ptr, alpha_values, 2, nullptr);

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
      static_cast<png_uint_32>(dpi * INCHES_PER_METER),
      static_cast<png_uint_32>(dpi * INCHES_PER_METER),
      PNG_RESOLUTION_METER);

   png_write_info(png_ptr, info_ptr);

   // Top margin
   row.assign(rowBytes, 0xff);
   for (int y = 0; y < margin * size; y++)
      png_write_row(png_ptr, row.data());

   // Data
   unsigned char *p = qrcode->data;
   for (int y = 0; y < qrcode->width; y++) {
      row.assign(rowBytes, 0xff);
      unsigned char *q = row.data() + margin * size / 8;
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

      for (int yy = 0; yy < size; yy++)
         png_write_row(png_ptr, row.data());
   }

   // Bottom margin
   row.assign(rowBytes, 0xff);
   for (int y = 0; y < margin * size; y++)
      png_write_row(png_ptr, row.data());
}

bool CPNG::initVars()
{
   pngError.clear();

   png_ptr = png_create_write_struct(PNG_LIBPNG_VER_STRING, this, onPngError, onPngWarning);
   if (png_ptr == nullptr) {
      errorMessage = "Error calling png_create_write_struct method.";
      return false;
   }

   info_ptr = png_create_info_struct(png_ptr);
   if (info_ptr == nullptr) {
      png_destroy_write_struct(&png_ptr, nullptr);
      errorMessage = "Error calling png_create_info_struct method.";
      return false;
   }

   return true;
}

void CPNG::freeVars()
{
   png_write_end(png_ptr, info_ptr);
   png_destroy_write_struct(&png_ptr, &info_ptr);
}
