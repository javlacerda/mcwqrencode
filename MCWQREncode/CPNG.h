#ifndef _CPNG_H
#define _CPNG_H

#include <string>
#include <vector>

#include "qrencode.h"
#include "png.h"

class CPNG
{
public:
    CPNG(const QRcode *qrcode_, const int tamanho_);
    ~CPNG();

    bool writePNG(const char *outfile);
    bool getPNG(std::vector<unsigned char> &output);

    std::wstring getErrorMessage() const;

private:
    void doWrite();
    bool initVars();
    void freeVars();

private:
    int margin;
    int size;
    int dpi;
    unsigned char fg_color[4];
    unsigned char bg_color[4];
    FILE *fp;
    std::wstring errorMessage;

    png_structp png_ptr;
    png_infop info_ptr;
    const QRcode *qrcode;

    static const double INCHES_PER_METER;

};

#endif