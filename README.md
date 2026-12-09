# mcwqrencode
MCWQREncode is an **Omnis Studio external component (xComp)** that provides functions to encode text into **QR Code**, outputting images in **PNG format** using the **vcpkg libqrencode** and **libpng**.


## Features

- Encode text (UTF-8) into **QR Code**
- Output formats:
  - PNG (in-memory or file; file names may contain non-ASCII characters)
- Configurable:
  - Module size in pixels (default 10)
  - QR Code version (1-40, or 0 for automatic)
  - Error correction level (L/M/Q/H, default L)
- Retrieve last error message


## Functions

- `$encode2png(text, size, pngimage, version, errorcorrectionrate)` - encodes the text into a PNG image returned in the binary variable `pngimage`.
- `$encode2pngfile(text, size, pngfilename, version, errorcorrectionrate)` - encodes the text and saves the PNG image to `pngfilename`.
- `$geterrormessage()` - returns the error message of the last operation.

The encode functions return `kTrue` on success and `kFalse` on error.


## Requirements

- **Omnis Studio**
- **Visual Studio 2022**
- **vcpkg package manager**
- libqrencode and libpng libraries via vcpkg (static triplet):

```bash
vcpkg install libqrencode:x64-windows-static libpng:x64-windows-static
```


## Acknowledgements

- libqrencode: https://github.com/fukuchi/libqrencode
- libpng: http://www.libpng.org/pub/png/libpng.html
- Microsoft vcpkg: https://vcpkg.io/en/
- Omnis Studio: www.omnis.net
