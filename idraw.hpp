#ifndef IDRAW_HPP
#define IDRAW_HPP
#include <cstddef>
#include <cstdint>
#include "pod_point.hpp"
namespace kas {
  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    // virtual char glyph() const = 0;
    // virtual uint32_t color() const = 0;
    // virtual char glpyph(p_t) const = 0;
    // virtual uint32_t color(p_t) const = 0;
    // virtual p_t begin(size_t ts) const = 0;
    // virtual p_t next(size_t ts, p_t curr) const = 0;
    virtual ~IDraw() = default;
  };
  void clear(IDraw ** shps, size_t size);
  void points(const IDraw* const* shps, size_t sz_shps, p_t** pts, size_t& sz);
}
#endif
