#include "blur.hpp"
#include <cmath>

void blur_horizontal(Byte *src, Byte *dst, int row, int width,
                     int bytes_per_row) {
  if (src == NULL || dst == NULL)
    return;

  int n = width * 3;
  Byte *src_row = src + row * bytes_per_row;
  Byte *dst_row = dst + row * bytes_per_row;
  const int hi = n - 1;

  for (int i = 0; i < n; i++) {
    float v = 0.0f;
    v += W_0 * (float)src_row[clamp_int(i, 0, hi)];
    v += W_1 * (float)src_row[clamp_int(i + 3, 0, hi)]; // +1 pixel
    v += W_2 * (float)src_row[clamp_int(i + 6, 0, hi)]; // +2 pixels
    v += W_3 * (float)src_row[clamp_int(i + 9, 0, hi)]; // +3 pixels
    v += W_1 * (float)src_row[clamp_int(i - 3, 0, hi)]; // -1 pixel
    v += W_2 * (float)src_row[clamp_int(i - 6, 0, hi)]; // -2 pixels
    v += W_3 * (float)src_row[clamp_int(i - 9, 0, hi)]; // -3 pixels

    v /= (float)W_SUM;

    int out = (int)std::lround(v);

    if (out < 0) {
      out = 0;
    }
    if (out > 255) {
      out = 255;
    }
    dst_row[i] = (Byte)out;
  }

  for (int i = n; i < bytes_per_row; i++) {
    dst_row[i] = src_row[i];
  }
}

void blur_vertical(Byte *src, Byte *dst, int row, int width, int height,
                   int bytes_per_row) {
  if (src == NULL || dst == NULL) {
    return;
  }
  const int n = width * 3;
  Byte *dst_row = dst + row * bytes_per_row;

  for (int i = 0; i < n; i++) {
    float v = 0.0f;
    for (int k = -3; k <= 3; k++) {

      int next_row = clamp_int(row + k, 0, height - 1);

      const Byte *src_row = src + next_row * bytes_per_row;

      float weight = W_3;

      if (k == 0) {
        weight = W_0;
      } else if (k == 1 || k == -1) {
        weight = W_1;
      } else if (k == 2 || k == -2) {
        weight = W_2;
      }
      v += weight * (float)(src_row[i]);
    }
    v /= (float)W_SUM;

    int out = (int)std::lround(v);

    if (out < 0) {
      out = 0;
    }
    if (out > 255) {
      out = 255;
    }
    dst_row[i] = (Byte)out;
  }
  for (int i = n; i < bytes_per_row; i++) {
    dst_row[i] = src[row * bytes_per_row + i];
  }
}

static int clamp_int(int v, int lo, int hi) {
  if (v < lo) {
    return lo;
  }
  if (v > hi) {
    return hi;
  }
  return v;
}
