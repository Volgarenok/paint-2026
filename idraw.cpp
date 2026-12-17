#include "idraw.hpp"
#include <stdexcept>
#include <vector>

void kas::clear(IDraw **shps, size_t size)
{
  for (size_t i = 0; i < size; ++i) {
    delete shps[i];
    shps[i] = nullptr;
  }
}

void kas::points(const IDraw* const* shps, size_t sz_shps,
                 p_t** pts, size_t& sz)
{
  if (pts == nullptr || (sz_shps > 0 && shps == nullptr)) {
    throw std::invalid_argument("Invalid points arguments");
  }

  if (*pts == nullptr && sz != 0) {
    throw std::invalid_argument("Invalid initial points array");
  }

  std::vector<p_t> result;

  if (*pts != nullptr) {
    result.insert(result.end(), *pts, *pts + sz);
  }

  for (size_t i = 0; i < sz_shps; ++i) {
    if (shps[i] == nullptr) {
      throw std::invalid_argument("Null shape");
    }

    const p_t first = shps[i]->begin();
    p_t current = first;

    do {
      result.push_back(current);
      current = shps[i]->next(current);
    } while (current != first);
  }

  p_t* new_pts = result.empty() ? nullptr : new p_t[result.size()];

  for (size_t i = 0; i < result.size(); ++i) {
    new_pts[i] = result[i];
  }

  delete[] *pts;
  *pts = new_pts;
  sz = result.size();
}