#ifndef IDRAW_RECT_HPP
#define IDRAW_RECT_HPP
#include "idraw.hpp"

namespace kas {
  // Контур прямоугольника, low - левый нижний угол, стороны не меньше 2
  struct Rect: IDraw {
    Rect(p_t low, int width, int height);
    p_t begin() const override;
    p_t next(p_t curr) const override;
    char glyph() const override;
  private:
    p_t low_, high_;
  };
}

#endif
