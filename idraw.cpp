#include "idraw.hpp"

namespace {
  void extend(kas::p_t ** pts, size_t & sz, kas::p_t p)
  {
    kas::p_t * res = new kas::p_t[sz + 1];
    for (size_t i = 0; i < sz; ++i) {
      res[i] = (*pts)[i];
    }
    res[sz] = p;
    delete [] *pts;
    *pts = res;
    ++sz;
  }
}

void kas::clear(IDraw ** shps, size_t size)
{
  for (size_t i = 0; i < size; ++i) {
    delete shps[i];
    shps[i] = nullptr;
  }
}

void kas::points(const IDraw * const * shps, size_t sz_shps, p_t ** pts, size_t & sz)
{
  for (size_t i = 0; i < sz_shps; ++i) {
    const p_t first = shps[i]->begin();
    p_t curr = first;
    do {
      extend(pts, sz, curr);
      curr = shps[i]->next(curr);
    } while (curr != first);
  }
}
