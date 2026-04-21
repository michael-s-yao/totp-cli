// Copyright 2026 Michael Yao @michael-s-yao
#include "src/base32.h"
#include <cstdint>
#include <string>
#include <vector>

std::vector<uint8_t> base32_decode(const std::string& input) {
  std::string trimmed = input;
  trimmed.erase(trimmed.find_last_not_of('=') + 1);

  std::vector<uint8_t> output;
  output.reserve((trimmed.size() * 5) / 8);

  uint32_t bits = 0;
  size_t pos, counter = 0;
  for (char c : trimmed) {
    if ((pos = std::string(B32_ALPHA).find(c)) == std::string::npos)
      continue;

    bits = (bits << 5) | static_cast<uint32_t>(pos);

    counter += 5;
    if (counter >= 8) {
      counter -= 8;
      output.push_back((bits >> counter) & 0xFF);
    }
  }
  return output;
}
