#include "idraw_rect.hpp"
#include <stdexcept>

kas::Rect::Rect(p_t low, int width, int height):
  low_(low),
  high_{low.x + width - 1, low.y + height - 1}
{
  if (width < 2 || height < 2) {
    throw std::invalid_argument("rect is too small");
  }
}

kas::p_t kas::Rect::begin() const
{
  return low_;
}

kas::p_t kas::Rect::next(p_t curr) const
{
  if (curr.x == low_.x && curr.y < high_.y) {
    return {curr.x, curr.y + 1};
  }
  if (curr.y == high_.y && curr.x < high_.x) {
    return {curr.x + 1, curr.y};
  }
  if (curr.x == high_.x && curr.y > low_.y) {
    return {curr.x, curr.y - 1};
  }
  return {curr.x - 1, curr.y};
}

char kas::Rect::glyph() const
{
  return '#';
}
