#include "idraw_pt.hpp"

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

