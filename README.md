# mcwqrencode
MCWQREncode is an **Omnis Studio external component (xComp)** that provides functions to encode text into **QR Code**, outputting images in **PNG format** using the **vcpkg libqrencode**.


## Features

- Encode text into **QR Code**
- Output formats:
  - PNG (in-memory or file)
- Configurable:
  - Image width & height
  - Margin size
  - Error correction level
- Retrieve last error message


## Requirements

- **Omnis Studio**
- **Visual Studio 2022**
- **vcpkg package manager**
- libqrencode library via vcpkg:

```bash
vcpkg install libqrencode:x64-windows
```


## Acknowledgements

- libqrencode: https://github.com/fukuchi/libqrencode
- Microsoft vcpkg: https://vcpkg.io/en/
- Omnis Studio: www.omnis.net

