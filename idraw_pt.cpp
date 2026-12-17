#include "idraw_pt.hpp"

kas::Point::Point(int x, int y):
  p_{x, y}
{}

kas::p_t kas::Point::begin() const
{
  return p_;
}

kas::p_t kas::Point::next(p_t) const
{
  return p_;
}

char kas::Point::glyph() const
{
  return '*';
}
