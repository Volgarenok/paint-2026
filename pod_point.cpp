#include "pod_point.hpp"

bool kas::operator==(p_t lhs, p_t rhs)
{
  return lhs.x == rhs.x && lhs.y == rhs.y;
}

bool kas::operator!=(p_t lhs, p_t rhs)
{
  return !(lhs == rhs);
}
