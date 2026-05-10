#include "bmp.hpp"
#include <string>

bool is_bmp_file(const char *fn) {
  std::string file_name(fn);
  return file_name.size() >= 4 &&
         file_name.compare(file_name.size() - 4, 4, ".bmp") == 0;
}
