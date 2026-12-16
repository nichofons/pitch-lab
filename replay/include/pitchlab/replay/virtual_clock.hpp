#pragma once

// Shared core: nothing in replay/ may depend on baseball-specific code.

#include <chrono>
#include <cstdint>

namespace pitchlab::replay {

// Maps game time to wall time at a fixed speed-up. A replay at speed 10 shows ten seconds of game time
// per second of wall time. The clock is advanced explicitly, never by reading the system clock, so a
// replay driven by it is deterministic and can be tested without sleeping.
class VirtualClock {
public:
  using Duration = std::chrono::microseconds;

  explicit VirtualClock(double speed);

  // Advance by an amount of wall time; game time advances by wall * speed.
  void advance_wall(Duration wall);

  [[nodiscard]] Duration game_time() const { return game_time_; }
  [[nodiscard]] double speed() const { return speed_; }

private:
  double speed_;
  Duration game_time_{0};
};

} // namespace pitchlab::replay
