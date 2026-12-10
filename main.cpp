#include <iostream>
#include <cstddef>
#include <cassert>
#include "paint.hpp"
int main() {
  int ret = 0;
  using kas::IDraw;
  using kas::Pt;
  using kas::p_t;
  using kas::frame_t;
  constexpr size_t SIZE = 3;
  IDraw* shps[SIZE] = {};
  p_t* dots[1] = {};
  char* cnv = nullptr;
  try {
    shps[0] = new Pt(p_t{1, 2});
    shps[1] = new Pt(p_t{6, 7});
    shps[2] = new Pt(p_t{-2, -4});
    size_t sz = 0;
    points(shps, SIZE, dots, sz);
    assert(sz == 3 && "bad points extraction");
    assert((dots[0][0] == p_t{1, 2}) && "bad point inside");
    frame_t fr = frame(dots[0], sz);
    cnv = canvas(fr);
    draw(fr, cnv, dots[0], sz);
    out(std::cout, fr, cnv);
  } catch (...) {
    ret = 1;
  }
  delete [] dots[0];
  clear(shps, SIZE);
  delete [] cnv;
  return ret;
}
