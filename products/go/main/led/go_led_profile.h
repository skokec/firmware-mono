#pragma once

#include <array>
#include <cstdint>

// The first range always starts at zero. Each following start is inclusive.
struct LedProfile {
  static constexpr uint8_t LEVELS = 6;
  static constexpr const char *COLORS[] = {"Green",  "Yellow", "Orange", "Red",
                                           "Purple", "Brown",  "Blue",   "White"};
  std::array<uint16_t, LEVELS> starts;
  std::array<uint8_t, LEVELS> colors = {0, 1, 2, 3, 4, 5};

  std::array<uint8_t, LEVELS> percent = {100, 100, 100, 100, 100, 100};

  bool operator==(const LedProfile &other) const {
    return starts == other.starts && colors == other.colors && percent == other.percent;
  }

  bool valid(uint16_t maximum) const {
    if (starts[0] != 0 || starts.back() > maximum)
      return false;
    for (uint8_t i = 0; i < LEVELS; ++i) {
      if (percent[i] > 100 || colors[i] >= std::size(COLORS) || (i && starts[i] <= starts[i - 1]))
        return false;
    }
    return true;
  }

  uint8_t level(float reading) const {
    uint8_t i = 0;
    while (i + 1 < LEVELS && reading >= starts[i + 1])
      ++i;
    return i;
  }
};

inline constexpr LedProfile AQI_LEVELS{{0, 51, 101, 151, 201, 301}};
inline constexpr LedProfile CO2_LEVELS{{0, 801, 1001, 1501, 2001, 3001}};
inline constexpr LedProfile PM25_LEVELS{{0, 5, 15, 25, 50, 100}};
