#include "timer.hpp"

std::ostream& operator<<(std::ostream& ostream, const com::masaers::timer& t)
{
  uint64_t ns = t.ns();
  uint64_t us = ns / 1000; ns = ns % 1000;
  uint64_t ms = us / 1000; us = us % 1000;
  uint64_t s = ms / 1000; ms = ms % 1000;
  uint64_t m = s / 60; s = s % 60;
  uint64_t h = m / 60; m = m % 60;
  ostream << std::setfill('0');
  if (h != 0) {
    ostream << h << ':' << std::setw(2) << m << ':';
  } else if (m != 0) {
    ostream << std::setw(2) << m << ':';
  }
  ostream << s;
  if (ms != 0 || us != 0 || ns != 0) {
    ostream << '.' << std::setw(3) << ms;
    if (us != 0 || ns != 0) {
      ostream << '\'' << std::setw(3) << us;
      if (ns != 0) {
	ostream << '\'' << std::setw(3) << ns;
      }
    }
  }
  return ostream;
}
