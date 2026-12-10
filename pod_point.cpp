#include "pod_point.hpp"

bool kas::operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}
bool kas::operator!=(p_t a, p_t b)
{
  return !(a == b);
}
