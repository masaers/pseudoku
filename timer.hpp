#pragma once
#include <chrono>
#include <iomanip>
#include <iosfwd>

namespace com::masaers {
  class timer {
  private:
    using Clock = std::chrono::high_resolution_clock;
    bool running_m{false};
    Clock::time_point mark_m{};
    Clock::duration total_m{0};
  public:
    timer& operator+=(const timer& x);
    timer operator+(const timer& x) const;
    void start();
    void stop();
    uint64_t ns() const;
  }; // timer
} // namespace com::masaers

std::ostream& operator<<(std::ostream& ostream, const com::masaers::timer& t);

#include "timer.ipp"
