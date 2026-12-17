#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include "idraw_pt.hpp"
#include "idraw_rect.hpp"

int main()
{
  using namespace kas;
  constexpr size_t count = 3;
  IDraw * shps[count] = {};
  p_t * pts = nullptr;
  size_t sz = 0;
  int code = 0;
  try {
    shps[0] = new Rect({0, 0}, 10, 5);
    shps[1] = new Point(3, 2);
    shps[2] = new Point(12, 6);

    points(shps, count, &pts, sz);
    p_t low = pts[0], high = pts[0];
    for (size_t i = 1; i < sz; ++i) {
      low = {std::min(low.x, pts[i].x), std::min(low.y, pts[i].y)};
      high = {std::max(high.x, pts[i].x), std::max(high.y, pts[i].y)};
    }
    std::vector< std::string > canvas(high.y - low.y + 1, std::string(high.x - low.x + 1, '.'));

    // По одной фигуре, чтобы знать, чей глиф ставить
    for (size_t i = 0; i < count; ++i) {
      delete [] pts;
      pts = nullptr;
      sz = 0;
      points(shps + i, 1, &pts, sz);
      for (size_t j = 0; j < sz; ++j) {
        canvas[high.y - pts[j].y][pts[j].x - low.x] = shps[i]->glyph();
      }
    }
    for (const std::string & row: canvas) {
      std::cout << row << '\n';
    }
  } catch (const std::exception & e) {
    std::cerr << e.what() << '\n';
    code = 1;
  }
  delete [] pts;
  clear(shps, count);
  return code;
}
