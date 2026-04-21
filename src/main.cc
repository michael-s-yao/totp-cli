// Copyright 2026 Michael Yao @michael-s-yao
#include <time.h>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>
#include "src/base32.h"
#include "src/store.h"
#include "src/totp.h"

int print_usage(const std::string& cmd);

int main(int argc, char* argv[]) {
  if (argc < 2)
    return print_usage("all");

  Store store(std::string(getenv("HOME")) + "/.totp/accounts.dat");
  const std::string cmd = argv[1];

  if (cmd == "add") {
    if (argc != 4)
      return print_usage(cmd);
    return store.add(argv[2], argv[3]);
  } else if (cmd == "modify") {
    if (argc != 4)
      return print_usage(cmd);
    return store.modify(argv[2], argv[3]);
  } else if (cmd == "delete") {
    if (argc != 3)
      return print_usage(cmd);
    return store.remove(argv[2]);
  } else if (cmd == "list") {
    if (argc != 2)
      return print_usage(cmd);
    return store.list();
  }

  const std::string secret_b32 = store.get(cmd);
  if (secret_b32.empty()) {
    fprintf(
      stderr,
      "Error: %s not found. Run `totp list` to see accounts.\n",
      cmd.c_str());
    return EXIT_FAILURE;
  }
  const std::vector<uint8_t> secret = base32_decode(secret_b32);

  uint64_t now = static_cast<uint64_t>(time(NULL));
  uint64_t remaining = REFRESH_INTERVAL_SEC - (now % REFRESH_INTERVAL_SEC);

  printf("Account    : %s\n", cmd.c_str());
  printf("Code       : %06d\n", totp_generate(secret, now));
  printf("Expires in : %llus\n", remaining);

  return EXIT_SUCCESS;
}

int print_usage(const std::string& cmd) {
  fprintf(stderr, "Usage:\n");
  if (cmd == "all")
    fprintf(stderr, "  totp <acct>                   Print current code\n");
  if (cmd == "add" || cmd == "all")
    fprintf(stderr, "  totp add <acct> <secret>      Add a new account\n");
  if (cmd == "modify" || cmd == "all")
    fprintf(
      stderr, "  totp modify <acct> <secret>   Update an existing account\n");
  if (cmd == "delete" || cmd == "all")
    fprintf(stderr, "  totp delete <acct>            Remove an account\n");
  if (cmd == "list" || cmd == "all")
    fprintf(stderr, "  totp list                     List all accounts\n");

  return EXIT_FAILURE;
}
