// Copyright 2026 Michael Yao @michael-s-yao
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <vector>
#include "src/base32.h"
#include "src/store.h"
#include "src/totp.h"

static int passed = 0;
static int failed = 0;

#define CHECK(cond) do { \
  if (cond) { \
    printf("  PASS: %s\n", #cond); \
    passed++; \
  } else { \
    printf("  FAIL: %s  (%s:%d)\n", #cond, __FILE__, __LINE__); \
    failed++; \
  } \
} while (0)

static std::string bytes_to_str(const std::vector<uint8_t>& v) {
  return std::string(v.begin(), v.end());
}

void test_base32_decode() {
  printf("base32_decode\n");

  // Test vectors from RFC4648.
  CHECK(base32_decode("").empty());
  CHECK(bytes_to_str(base32_decode("MY======")) == "f");
  CHECK(bytes_to_str(base32_decode("MZXQ====")) == "fo");
  CHECK(bytes_to_str(base32_decode("MZXW6===")) == "foo");
  CHECK(bytes_to_str(base32_decode("MZXW6YQ=")) == "foob");
  CHECK(bytes_to_str(base32_decode("MZXW6YTB")) == "fooba");
  CHECK(bytes_to_str(base32_decode("MZXW6YTBOI======")) == "foobar");

  CHECK(base32_decode("my======").empty());
}

void test_store() {
  printf("Store\n");

  const std::string path = "/tmp/totp_test_accounts.dat";
  remove(path.c_str());

  {
    Store s(path);
    CHECK(s.get("github") == "");
    CHECK(s.add("github", "SECRETABC") == EXIT_SUCCESS);
    CHECK(s.get("github") == "SECRETABC");
    CHECK(s.add("github", "OTHER") == EXIT_FAILURE);
  }

  {
    Store s(path);
    CHECK(s.get("github") == "SECRETABC");

    CHECK(s.modify("github", "NEWSECRET") == EXIT_SUCCESS);
    CHECK(s.get("github") == "NEWSECRET");
    CHECK(s.modify("nonexistent", "X") == EXIT_FAILURE);
  }

  {
    Store s(path);
    CHECK(s.get("github") == "NEWSECRET");

    CHECK(s.remove("github") == EXIT_SUCCESS);
    CHECK(s.get("github") == "");
    CHECK(s.remove("github") == EXIT_FAILURE);
  }

  {
    Store s(path);
    CHECK(s.add("alice", "AAA") == EXIT_SUCCESS);
    CHECK(s.add("bob", "BBB") == EXIT_SUCCESS);
    CHECK(s.get("alice") == "AAA");
    CHECK(s.get("bob") == "BBB");
  }

  remove(path.c_str());
}

void test_totp_generate() {
  printf("totp_generate\n");

  const std::vector<uint8_t> key = {
    '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
    '1', '2', '3', '4', '5', '6', '7', '8', '9', '0'
  };

  // Test vectors from RFC6238.
  CHECK(totp_generate(key, 59) == 287082);
  CHECK(totp_generate(key, 1111111109) == 81804);
  CHECK(totp_generate(key, 1111111111) ==  50471);
  CHECK(totp_generate(key, 1234567890) ==   5924);
  CHECK(totp_generate(key, 2000000000) == 279037);

  CHECK(totp_generate(key, 60) == totp_generate(key, 89));
  CHECK(totp_generate(key, 59) != totp_generate(key, 60));
}

int main() {
  test_base32_decode();
  test_store();
  test_totp_generate();

  printf("\n%d passed, %d failed\n", passed, failed);
  return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
