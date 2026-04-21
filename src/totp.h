// Copyright 2026 Michael Yao @michael-s-yao
#pragma once

#include <cstdint>
#include <vector>

static const uint64_t REFRESH_INTERVAL_SEC = 30;

uint32_t totp_generate(const std::vector<uint8_t>& secret, const uint64_t& ts);
