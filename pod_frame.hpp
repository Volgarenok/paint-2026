#ifndef POD_FRAME_HPP
#define POD_FRAME_HPP
#include <cstddef>
#include <iosfwd>
#include "pod_point.hpp"
namespace kas {
  struct frame_t { p_t aa, bb; };
  size_t cols(frame_t);
  size_t rows(frame_t);

  frame_t frame(const p_t* pts, size_t size);
  char* canvas(frame_t);
  void draw(frame_t fr, char* cnv, const p_t* pts, size_t size);
  void out(std::ostream&, frame_t, const char*);
}
#endif
