#include <iostream>
#include <cstddef>
#include <cassert>
namespace kas {
  struct p_t { int x, y; };
  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };
  bool operator!=(p_t a, p_t b);
  bool operator==(p_t a, p_t b);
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
  void clear(IDraw ** shps, size_t size) {
    for (size_t i = 0; i < size; ++i) {
      delete shps[i];
    }
  }
  void points(const IDraw& shp, p_t** pts, size_t& sz, size_t& cap) {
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
  void points(const IDraw* const* shps, size_t sz_shps,
   p_t** pts, size_t& sz)
  {
    size_t cap = 0;
    for (size_t i = 0; i < sz_shps; ++i) {
      points(*(shps[i]), pts, sz, cap);
    }
  }
  struct Pt: IDraw {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
   private:
    p_t a;
  };
  struct frame_t { p_t aa, bb; };
  frame_t frame(const p_t* pts, size_t size);
  size_t cols(frame_t);
  size_t rows(frame_t);
  char* canvas(frame_t);
  void draw(frame_t fr, char* cnv,
   const p_t* pts, size_t size)
  {
    size_t r = rows(fr);
    size_t c = cols(fr);
    for (size_t i = 0; i < r * c; ++i) {
      cnv[i] = '.';
    }
    for (size_t i = 0; i < size; ++i) {
      int x = pts[i].x;
      int y = pts[i].y;
      assert(fr.aa.x <= x && "fr.aa.x is minx");
      size_t dx = x - fr.aa.x;
      assert(y <= fr.bb.y && "fr.bb.y is maxy");
      size_t dy = fr.bb.y - y;
      cnv[dy * c + dx] = '*';
    }
  }
  void out(std::ostream&, frame_t, const char*);
}

int main() {
  using kas::IDraw;
  using kas::Pt;
  using kas::p_t;
  using kas::frame_t;
  constexpr size_t SIZE = 3;
  IDraw* shps[SIZE] = {};
  try {
    shps[0] = new Pt(p_t{1, 2});
    shps[1] = new Pt(p_t{6, 7});
    shps[2] = new Pt(p_t{-2, -4});
  } catch (...) {
    clear(shps, SIZE);
    return 1;
  }
  p_t* dots[1] = {};
  size_t sz = 0;
  try {
    points(shps, SIZE, dots, sz);
  } catch (...) {
    clear(shps, SIZE);
    return 1;
  }
  assert(sz == 3 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");

  frame_t fr = frame(dots[0], sz);
  char* cnv = canvas(fr); // TODO: handle exception
  draw(fr, cnv, dots[0], sz);
  out(std::cout, fr, cnv);

  delete [] dots[0];
  clear(shps, SIZE);
}
kas::frame_t kas::frame(const p_t* pts, size_t sz)
{
  assert(sz > 0 && "sz should be atleast 1");
  int minx = pts[0].x, maxx = minx;
  int miny = pts[0].y, maxy = miny;
  for (size_t i = 1; i < sz; ++i) {
    const int x = pts[i].x;
    const int y = pts[i].y;
    minx = std::min(minx, x);
    maxx = std::max(maxx, x);
    miny = std::min(miny, y);
    maxy = std::max(maxy, y);
  }
  const p_t aa{minx, miny};
  const p_t bb{maxx, maxy};
  return {aa, bb};
}
size_t kas::cols(frame_t fr)
{
  return fr.bb.x - fr.aa.x + 1;
}
size_t kas::rows(frame_t fr)
{
  return fr.bb.y - fr.aa.y + 1;
}
char* kas::canvas(frame_t fr)
{
  return new char[cols(fr) * rows(fr)];
}
void kas::out(std::ostream& os, frame_t fr, const char* chs)
{
  for (size_t i = 0; i < rows(fr); ++i) {
    for (size_t j = 0; j < cols(fr); ++j) {
      os << chs[i * cols(fr) + j];
    }
    os << "\n";
  }
}

kas::Pt::Pt(p_t t):
 a{t}
{}
kas::p_t kas::Pt::begin() const
{
  return a;
}
kas::p_t kas::Pt::next(p_t) const
{
  return a;
}

bool kas::operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}
bool kas::operator!=(p_t a, p_t b)
{
  return !(a == b);
}
