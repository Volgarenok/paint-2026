#include "idraw.hpp"
template< class T >
T* extend(const T* a, size_t sz, size_t d) {
  T* r = new T[sz + d];
  for (size_t i = 0; i < sz; ++i) {
    try {
      r[i] = a[i];
    } catch (...) {
      delete [] r;
      throw;
    }
  }
  return r;
}

void kas::clear(IDraw ** shps, size_t size) {
  for (size_t i = 0; i < size; ++i) {
    delete shps[i];
  }
}
static void points(const kas::IDraw& shp, kas::p_t** pts, size_t& sz, size_t& cap)
{
  using kas::p_t;
  size_t cap_res = !(*pts) ? 1 : cap;
  size_t sz_res = !(*pts) ? 0 : sz;
  p_t* res = !(*pts) ? new p_t[cap_res] : *pts;

  p_t first = shp.begin(), start = first;
  do {
    if (sz_res == cap_res) {
      try {
        p_t* tmp = extend(res, sz_res, sz_res);
        delete [] res;
        res = tmp;
        cap_res *= 2;
      } catch (...) {
        *pts = res;
        sz = sz_res;
        cap = cap_res;
        throw;
      }
    }
    res[sz_res++] = first;
    first = shp.next(first);
  } while (first != start);
  sz = sz_res;
  cap = cap_res;
  *pts = res;
}

void kas::points(const IDraw* const* shps, size_t sz_shps, p_t** pts, size_t& sz) {
  size_t cap = 0;
  for (size_t i = 0; i < sz_shps; ++i) {
    ::points(*(shps[i]), pts, sz, cap);
  }
}
