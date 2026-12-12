#include "mario/assets/level_loader.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>

using mario::assets::parseLevel;

TEST_CASE("LevelParse_BottomRowIsYZero") {
  const auto level = parseLevel("; comment\n"
                                "..B.\n"
                                ".P..\n"
                                "####\n");
  REQUIRE(level);
  CHECK(level->width == 4);
  CHECK(level->height == 3);
  CHECK(level->at(0, 0) == '#');
  CHECK(level->at(2, 2) == 'B');
  CHECK(level->spawn_x == 1);
  CHECK(level->spawn_y == 1);
  CHECK(level->at(1, 1) == '.');
}

TEST_CASE("LevelParse_PadsShortRowsAndHandlesCrlf") {
  const auto level = parseLevel("P\r\n###\r\n");
  REQUIRE(level);
  CHECK(level->width == 3);
  CHECK(level->at(2, 1) == '.');
}

TEST_CASE("LevelParse_RejectsMissingSpawn") {
  std::string error;
  CHECK_FALSE(parseLevel("####\n", &error));
  CHECK(error.find("spawn") != std::string::npos);
}

TEST_CASE("LevelParse_RejectsDuplicateSpawn") {
  std::string error;
  CHECK_FALSE(parseLevel("PP\n##\n", &error));
  CHECK(error.find("more than one") != std::string::npos);
}

TEST_CASE("LevelParse_RejectsUnknownGlyph") {
  std::string error;
  CHECK_FALSE(parseLevel("P.\n#x\n", &error));
  CHECK(error.find("'x'") != std::string::npos);
}
