#include "mario/app/fixed_timestep.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <limits>

using mario::app::FixedTimestep;

TEST_CASE("FixedTimestep_RunsOneStepPerFixedDt") {
  FixedTimestep clock;
  clock.fixed_dt = 0.01;
  CHECK(clock.advance(0.035) == 3);
  CHECK(clock.alpha() == Catch::Approx(0.5));
}

TEST_CASE("FixedTimestep_CarriesRemainderToNextFrame") {
  FixedTimestep clock;
  clock.fixed_dt = 0.01;
  CHECK(clock.advance(0.006) == 0);
  CHECK(clock.advance(0.006) == 1);
  CHECK(clock.alpha() == Catch::Approx(0.2));
}

TEST_CASE("FixedTimestep_ClampsLongStalls") {
  FixedTimestep clock;
  clock.fixed_dt = 0.125;
  clock.max_frame_dt = 0.5;
  CHECK(clock.advance(10.0) == 4);
}

TEST_CASE("FixedTimestep_IgnoresInvalidFrameTimes") {
  FixedTimestep clock;
  CHECK(clock.advance(-1.0) == 0);
  CHECK(clock.advance(std::numeric_limits<double>::quiet_NaN()) == 0);
  CHECK(clock.accumulator == 0.0);
}
