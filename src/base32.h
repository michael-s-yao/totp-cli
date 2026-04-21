// Copyright 2026 Michael Yao @michael-s-yao
#pragma once

#include <cstdint>
#include <string>
#include <vector>

static const char B32_ALPHA[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";

std::vector<uint8_t> base32_decode(const std::string& input);
