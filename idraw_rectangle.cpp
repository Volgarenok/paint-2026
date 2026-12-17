#include "idraw_rectangle.hpp"
#include <algorithm>

kas::Rectangle::Rectangle(p_t first, p_t second):
  min_{std::min(first.x, second.x),
       std::min(first.y, second.y)},
  max_{std::max(first.x, second.x),
       std::max(first.y, second.y)}
{}

kas::p_t kas::Rectangle::begin() const
{
  return min_;
}

kas::p_t kas::Rectangle::next(p_t curr) const
{
  if (min_ == max_) {
    return min_;
  }

  if (curr.y == min_.y && curr.x < max_.x) {
    return {curr.x + 1, curr.y};
  }

  if (curr.x == max_.x && curr.y < max_.y) {
    return {curr.x, curr.y + 1};
  }

  if (curr.y == max_.y && curr.x > min_.x) {
    return {curr.x - 1, curr.y};
  }

  if (curr.x == min_.x && curr.y > min_.y) {
    return {curr.x, curr.y - 1};
  }

  return min_;
}