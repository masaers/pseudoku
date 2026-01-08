inline com::masaers::timer& com::masaers::timer::operator+=(const timer& x)
{
  total_m += x.total_m;
  if (x.running_m) {
    total_m += Clock::now() - x.mark_m;
  }
  return *this;
}

inline com::masaers::timer com::masaers::timer::operator+(const timer& x) const
{
  timer result(x);
  result.stop();
  result += *this;
  return result;
}

inline void com::masaers::timer::start()
{
  if (! running_m) {
    mark_m = Clock::now();
    running_m = true;
  }
}

inline void com::masaers::timer::stop()
{
  if (running_m) {
    total_m += Clock::now() - mark_m;
    running_m = false;
  }
}

inline uint64_t com::masaers::timer::ns() const
{
  uint64_t result = std::chrono::duration_cast<std::chrono::nanoseconds>(total_m).count();
  if (running_m) {
    result += std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - mark_m).count();
  }
  return result;
}
