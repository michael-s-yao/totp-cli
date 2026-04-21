// Copyright 2026 Michael Yao @michael-s-yao
#include <openssl/hmac.h>
#include <cstdint>
#include <vector>
#include "src/totp.h"

uint32_t totp_generate(
  const std::vector<uint8_t>& secret, const uint64_t& ts
) {
  uint64_t counter = __builtin_bswap64(ts/ REFRESH_INTERVAL_SEC);

  unsigned int SHA1_DIGEST_SIZE = 20;
  std::vector<uint8_t> digest;
  digest.reserve(SHA1_DIGEST_SIZE);

  HMAC(
    EVP_sha1(),
    secret.data(),
    secret.size(),
    (uint8_t*) &counter,
    sizeof(counter),
    digest.data(),
    &SHA1_DIGEST_SIZE);

  size_t offset = digest[19] & 0x0F;
  uint32_t code = ((digest[offset] & 0x7F) << 24)
    | ((digest[offset + 1] & 0xFF) << 16)
    | ((digest[offset + 2] & 0xFF) << 8)
    | ((digest[offset + 3] & 0xFF));

  return code % 1000000;
}

