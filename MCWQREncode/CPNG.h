#ifndef _CPNG_H
#define _CPNG_H

#include <cstdio>
#include <string>
#include <vector>

#include "qrencode.h"
#include "png.h"

class CPNG
{
public:
   // File names are UTF-16 on Windows (_wfopen) and UTF-8 on other platforms (fopen)
#ifdef _WIN32
   typedef std::wstring FileName;
#else
   typedef std::string FileName;
#endif

   CPNG(const QRcode *qrcode_, const int size_);
   ~CPNG();

   bool writePNG(const FileName &outfile);
   bool getPNG(std::vector<unsigned char> &output);

   std::string getErrorMessage() const;

private:
   void doWrite();
   bool initVars();
   void freeVars();

   static void onPngError(png_structp png_ptr, png_const_charp message);
   static void onPngWarning(png_structp png_ptr, png_const_charp message);

private:
   int margin;
   int size;
   int dpi;
   unsigned char fg_color[4];
   unsigned char bg_color[4];
   FILE *fp;
   std::string errorMessage;
   std::string pngError;

   // Kept as a member: libpng reports errors with longjmp, which skips the destructors of local objects
   std::vector<unsigned char> row;

   png_structp png_ptr;
   png_infop info_ptr;
   const QRcode *qrcode;

   static const double INCHES_PER_METER;
};

#endif
