# Lab 4 — Parallel Gaussian Blur

A multi-threaded 2-step Gaussian blur for 24-bit BMP images. Workers
dynamically pull one row at a time from a shared counter (`next_row`),
synchronized with a hand-written `Mutex` and a `gather()` barrier between
the horizontal and vertical passes.

## Build

```bash
make
```

## Usage

```bash
./GaussianBlur [n] [c] [bmp]
```

- `n` — number of times to apply the blur
- `c` — number of parallel worker threads
- `bmp` — path to a 24-bit BMP input file

The result is written to `result.bmp` in the current directory, and the
elapsed wall-clock time is printed to stdout.

## Example

Blur `images/lion.bmp` 10 times using 8 workers:

```bash
./GaussianBlur 10 8 images/lion.bmp
```

### Input — `images/lion.bmp`

<img src="images/lion.bmp" alt="lion input" width="480">

### Output — `result.bmp`

<img src="result.bmp" alt="blurred lion result" width="480">

## Files

- `main.cpp` — argument parsing, BMP I/O, thread spawn/join, timing
- `blur.{hpp,cpp}` — `blur_horizontal` / `blur_vertical` Gaussian kernels
- `mutex.{hpp,cpp}` — custom mutex used by the workers
- `bmp.{hpp,cpp}` — BMP file/info header structs
