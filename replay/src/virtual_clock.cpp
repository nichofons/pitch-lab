#include "pitchlab/replay/virtual_clock.hpp"

#include <cmath>
#include <stdexcept>

namespace pitchlab::replay {

VirtualClock::VirtualClock(double speed) : speed_(speed) {
  if (!(speed > 0.0) || !std::isfinite(speed)) {
    throw std::invalid_argument("VirtualClock speed must be positive and finite");
  }
}

void VirtualClock::advance_wall(Duration wall) {
  const auto scaled = std::llround(static_cast<double>(wall.count()) * speed_);
  game_time_ += Duration{static_cast<Duration::rep>(scaled)};
}

} // namespace pitchlab::replay
