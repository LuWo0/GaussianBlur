#pragma once
#include "bmp.hpp"

#define W_0 0.22508352
#define W_1 0.11098164
#define W_2 0.01330373
#define W_3 0.00038771
#define W_SUM (W_0 + 2.0 * W_1 + 2.0 * W_2 + 2.0 * W_3)

void blur_horizontal(Byte *src, Byte *dst, int row, int width,
                     int bytes_per_row);
void blur_vertical(Byte *src, Byte *dst, int row, int width, int height,
                   int bytes_per_row);
static int clamp_int(int v, int lo, int hi);
