#ifndef IDRAW_RECTANGLE_HPP
#define IDRAW_RECTANGLE_HPP

#include "idraw.hpp"

namespace kas {
  struct Rectangle: IDraw {
    Rectangle(p_t first, p_t second);

    p_t begin() const override;
    p_t next(p_t curr) const override;

   private:
    p_t min_;
    p_t max_;
  };
}

#endif