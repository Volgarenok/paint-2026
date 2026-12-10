#include "pod_frame.hpp"
#include <cassert>
#include <iostream>

kas::frame_t kas::frame(const p_t* pts, size_t sz)
{
  assert(sz > 0 && "sz should be atleast 1");
  int minx = pts[0].x, maxx = minx;
  int miny = pts[0].y, maxy = miny;
  for (size_t i = 1; i < sz; ++i) {
    const int x = pts[i].x;
    const int y = pts[i].y;
    minx = std::min(minx, x);
    maxx = std::max(maxx, x);
    miny = std::min(miny, y);
    maxy = std::max(maxy, y);
  }
  const p_t aa{minx, miny};
  const p_t bb{maxx, maxy};
  return {aa, bb};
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
      os << chs[i * cols(fr) + j];
    }
    os << "\n";
  }
}

void kas::draw(frame_t fr, char* cnv,
 const p_t* pts, size_t size)
{
  size_t r = rows(fr);
  size_t c = cols(fr);
  for (size_t i = 0; i < r * c; ++i) {
    cnv[i] = '.';
  }
  for (size_t i = 0; i < size; ++i) {
    int x = pts[i].x;
    int y = pts[i].y;
    assert(fr.aa.x <= x && "fr.aa.x is minx");
    size_t dx = x - fr.aa.x;
    assert(y <= fr.bb.y && "fr.bb.y is maxy");
    size_t dy = fr.bb.y - y;
    cnv[dy * c + dx] = '*';
  }
}
