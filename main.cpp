#include <iostream>
#include <cstddef>
#include <cassert>
#include <exception>
#include "paint.hpp"

int main()
{
  using kas::IDraw;
  using kas::Pt;
  using kas::Rectangle;
  using kas::p_t;
  using kas::frame_t;

  constexpr size_t SIZE = 3;

  IDraw* shps[SIZE] = {};
  p_t* dots = nullptr;
  char* cnv = nullptr;
  size_t sz = 0;

  try {
    shps[0] = new Pt(p_t{1, 2});
    shps[1] = new Pt(p_t{6, 7});
    shps[2] = new Rectangle(p_t{-2, -4}, p_t{2, 0});

    kas::points(shps, SIZE, &dots, sz);

    assert(sz == 18);
    assert((dots[0] == p_t{1, 2}));
    assert((dots[1] == p_t{6, 7}));

    frame_t fr = kas::frame(dots, sz);

    cnv = kas::canvas(fr);
    kas::draw(fr, cnv, dots, sz);
    kas::out(std::cout, fr, cnv);
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    delete[] dots;
    delete[] cnv;
    kas::clear(shps, SIZE);
    return 1;
  }

  delete[] dots;
  delete[] cnv;
  kas::clear(shps, SIZE);

  return 0;
}