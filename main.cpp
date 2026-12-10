#include <iostream>
#include <cstddef>
#include <cassert>
#include "pod_point.hpp"
#include "pod_frame.hpp"
#include "idraw.hpp"
#include "idraw_pt.hpp"

int main() {
  using kas::IDraw;
  using kas::Pt;
  using kas::p_t;
  using kas::frame_t;
  constexpr size_t SIZE = 3;
  IDraw* shps[SIZE] = {};
  try {
    shps[0] = new Pt(p_t{1, 2});
    shps[1] = new Pt(p_t{6, 7});
    shps[2] = new Pt(p_t{-2, -4});
  } catch (...) {
    clear(shps, SIZE);
    return 1;
  }
  p_t* dots[1] = {};
  size_t sz = 0;
  try {
    points(shps, SIZE, dots, sz);
  } catch (...) {
    clear(shps, SIZE);
    return 1;
  }
  assert(sz == 3 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");

  frame_t fr = frame(dots[0], sz);
  char* cnv = canvas(fr); // TODO: handle exception
  draw(fr, cnv, dots[0], sz);
  out(std::cout, fr, cnv);

  delete [] dots[0];
  clear(shps, SIZE);
}
