#ifndef IDRAW_PT_HPP
#define IDRAW_PT_HPP
#include "idraw.hpp"

namespace kas {
  struct Point: IDraw {
    Point(int x, int y);
    p_t begin() const override;
    p_t next(p_t curr) const override;
    char glyph() const override;
  private:
    p_t p_;
  };
}

#endif
