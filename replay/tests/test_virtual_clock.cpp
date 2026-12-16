#include <doctest/doctest.h>

#include <stdexcept>

#include "pitchlab/replay/virtual_clock.hpp"

using pitchlab::replay::VirtualClock;
using namespace std::chrono_literals;

TEST_CASE("game time advances at the configured speed") {
  VirtualClock clock{10.0};
  clock.advance_wall(1s);
  CHECK(clock.game_time() == 10s);
  clock.advance_wall(250ms);
  CHECK(clock.game_time() == 12500ms);
}

TEST_CASE("non-positive or non-finite speeds are rejected") {
  CHECK_THROWS_AS(VirtualClock{0.0}, std::invalid_argument);
  CHECK_THROWS_AS(VirtualClock{-1.0}, std::invalid_argument);
}
