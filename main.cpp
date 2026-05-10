
#include <cstdlib>
#include <iostream>
#include <pthread.h>
#include <time.h>

#include "blur.hpp"
#include "bmp.hpp"
#include "mutex.hpp"

struct TParams {
  Byte *data;
  Byte *tmp;
  int id;
  int n;
  int width, height, bytes_per_row;
  int *next_row;
  int n_blur;
  std::atomic_int *arrived;
  Mutex *m;
};

void *worker(void *p) {
  TParams *tparams = (TParams *)p;
  int width = tparams->width;
  int height = tparams->height;
  int gather_id = 1;

  for (int i = 0; i < tparams->n_blur; i++) {
    while (1) {
      mutex_lock(tparams->m);
      if (*tparams->next_row >= height) {
        mutex_unlock(tparams->m);
        break;
      }
      int row = (*tparams->next_row)++;
      mutex_unlock(tparams->m);
      blur_horizontal(tparams->data, tparams->tmp, row, width,
                      tparams->bytes_per_row);
    }
    gather(tparams->arrived, gather_id++, tparams->id, tparams->n);
    mutex_lock(tparams->m);
    *tparams->next_row = 0;
    mutex_unlock(tparams->m);

    while (1) {
      mutex_lock(tparams->m);
      if (*tparams->next_row >= height) {
        mutex_unlock(tparams->m);
        break;
      }
      int row = (*tparams->next_row)++;
      mutex_unlock(tparams->m);
      blur_vertical(tparams->tmp, tparams->data, row, width, height,
                    tparams->bytes_per_row);
    }
    gather(tparams->arrived, gather_id++, tparams->id, tparams->n);

    if (i + 1 < tparams->n_blur) {
      mutex_lock(tparams->m);
      *tparams->next_row = 0;
      mutex_unlock(tparams->m);
    }
  }

  return NULL;
}

static uint64_t now_us(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000000ULL + (uint64_t)ts.tv_nsec / 1000ULL;
}

int main(int argc, char *argv[]) {
  if (argc != 4) {
    std::cout << "Usage: " << argv[0] << "[n] [c] [bmp]" << std::endl;
    return EXIT_FAILURE;
  }

  int n_blur = atoi(argv[1]);
  int c_workers = atoi(argv[2]);
  FILE *bmp = fopen(argv[3], "rb");

  if (bmp == NULL) {
    perror(argv[0]);
    return EXIT_FAILURE;
  }

  BMPFileHeader fh;
  BMPInfoLoader fih;

  fread(&fh.bfType, sizeof(short), 1, bmp);
  fread(&fh.bfSize, sizeof(int), 1, bmp);
  fread(&fh.bfReserved1, sizeof(short), 1, bmp);
  fread(&fh.bfReserved2, sizeof(short), 1, bmp);
  fread(&fh.bfOffBits, sizeof(int), 1, bmp);

  fread(&fih, sizeof(fih), 1, bmp);

  int width = fih.biWidth;
  int height = abs(fih.biHeight);
  int bytes_per_row = ((width * 3 + 3) / 4) * 4;
  int next_row = 0;

  if (fih.biSizeImage == 0) {
    fih.biSizeImage = bytes_per_row * height;
  }

  Byte *data = (Byte *)malloc(fih.biSizeImage);
  Byte *tmp = (Byte *)malloc(fih.biSizeImage);
  if (data == NULL || tmp == NULL) {
    free(data);
    free(tmp);
    fclose(bmp);
    return EXIT_FAILURE;
  }
  fread(data, fih.biSizeImage, 1, bmp);

  Mutex m;
  mutex_init(&m);

  pthread_t threads[c_workers];
  TParams tparams[c_workers];
  std::atomic_int arrived[c_workers];
  for (int j = 0; j < c_workers; j++) {
    arrived[j].store(0, std::memory_order_relaxed);
  }
  uint64_t t1 = now_us();

  for (int i = 0; i < c_workers; i++) {
    tparams[i].id = i;
    tparams[i].n = c_workers;
    tparams[i].n_blur = n_blur;
    tparams[i].m = &m;
    tparams[i].height = height;
    tparams[i].width = width;
    tparams[i].data = data;
    tparams[i].tmp = tmp;
    tparams[i].bytes_per_row = bytes_per_row;
    tparams[i].next_row = &next_row;
    tparams[i].arrived = arrived;
    pthread_create(&threads[i], NULL, worker, &tparams[i]);
  }
  for (int i = 0; i < c_workers; i++) {
    pthread_join(threads[i], 0);
  }
  uint64_t t2 = now_us();
  std::cout << "Took " << (t2 - t1) / 1000 << " ms." << std::endl;

  FILE *result = fopen("result.bmp", "wb");

  fwrite(&fh.bfType, sizeof(short), 1, result);
  fwrite(&fh.bfSize, sizeof(int), 1, result);
  fwrite(&fh.bfReserved1, sizeof(short), 1, result);
  fwrite(&fh.bfReserved2, sizeof(short), 1, result);
  fwrite(&fh.bfOffBits, sizeof(int), 1, result);

  fwrite(&fih, sizeof(fih), 1, result);
  fwrite(data, fih.biSizeImage, 1, result);

  fclose(result);
  fclose(bmp);
  free(data);
  free(tmp);

  return EXIT_SUCCESS;
}
