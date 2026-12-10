#ifndef POD_POINT_HPP
#define POD_POINT_HPP
namespace kas {
  struct p_t { int x, y; };
  bool operator!=(p_t a, p_t b);
  bool operator==(p_t a, p_t b);
}
#endif
