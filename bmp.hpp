#pragma once

typedef unsigned char Byte;

struct BMPFileHeader {
  unsigned short bfType;      // 'BM' 0x4D42
  unsigned int bfSize;        // File size in bytes
  unsigned short bfReserved1; // Must be 0
  unsigned short bfReserved2; // Must be 0
  unsigned int bfOffBits;     // offset to pixel data
};

struct BMPInfoLoader {
  unsigned int biSize; // Header size
  int biWidth;
  int biHeight;
  unsigned short biPlanes;
  unsigned short biBitCount;
  unsigned int biCompression;
  unsigned int biSizeImage;
  int biXPelsPerMeter;
  int biYPelsPerMeter;
  unsigned int biClrUsed;
  unsigned int biClrImportant;
};

bool is_bmp_file(const char *fn);
