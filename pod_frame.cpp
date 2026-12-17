#include "pod_frame.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>

kas::frame_t kas::frame(const p_t* pts, size_t sz)
{
  assert(sz > 0 && "sz should be at least 1");

  int minx = pts[0].x;
  int maxx = minx;
  int miny = pts[0].y;
  int maxy = miny;

  for (size_t i = 1; i < sz; ++i) {
    minx = std::min(minx, pts[i].x);
    maxx = std::max(maxx, pts[i].x);
    miny = std::min(miny, pts[i].y);
    maxy = std::max(maxy, pts[i].y);
  }

  return {{minx, miny}, {maxx, maxy}};
}

size_t kas::cols(frame_t fr)
{
  return fr.bb.x - fr.aa.x + 1;
}

size_t kas::rows(frame_t fr)
{
  return fr.bb.y - fr.aa.y + 1;
}

char* kas::canvas(frame_t fr)
{
  return new char[cols(fr) * rows(fr)];
}

void kas::out(std::ostream& os, frame_t fr, const char* chs)
{
  for (size_t i = 0; i < rows(fr); ++i) {
    for (size_t j = 0; j < cols(fr); ++j) {
      const char symbol = chs[i * cols(fr) + j];

      if (symbol == '*') {
        os << "\033[92m" << symbol << "\033[0m";
      } else {
        os << symbol;
      }
    }
    os << '\n';
  }
}

void kas::draw(frame_t fr, char* cnv,
               const p_t* pts, size_t size)
{
  const size_t r = rows(fr);
  const size_t c = cols(fr);

  for (size_t i = 0; i < r * c; ++i) {
    cnv[i] = '.';
  }

  for (size_t i = 0; i < size; ++i) {
    const int x = pts[i].x;
    const int y = pts[i].y;

    assert(fr.aa.x <= x && x <= fr.bb.x);
    assert(fr.aa.y <= y && y <= fr.bb.y);

    const size_t dx = x - fr.aa.x;
    const size_t dy = fr.bb.y - y;

    cnv[dy * c + dx] = '*';
  }
}