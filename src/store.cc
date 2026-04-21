// Copyright 2026 Michael Yao @michael-s-yao
#include <sys/stat.h>
#include <stdio.h>
#include <fstream>
#include <map>
#include <string>
#include <utility>
#include "src/base32.h"
#include "src/store.h"

Store::Store() : path_(std::string(getenv("HOME")) + "/.totp/accounts.dat") {
  std::string store_dir = path_.substr(0, path_.rfind('/'));
  mkdir(store_dir.c_str(), 700);
  load();
}

Store::Store(const std::string& path) : path_(path) {
  std::string store_dir = path_.substr(0, path_.rfind('/'));
  mkdir(store_dir.c_str(), 700);
  load();
}

int Store::add(const std::string &account, const std::string &secret) {
  if (accounts_.count(account)) {
    fprintf(stderr, "Error: account %s already exists.\n", account.c_str());
    return EXIT_FAILURE;
  }
  accounts_[account] = secret;
  return save();
}

int Store::modify(const std::string &account, const std::string &secret) {
  if (!accounts_.count(account)) {
    fprintf(stderr, "Error: account %s does not exist.\n", account.c_str());
    return EXIT_FAILURE;
  }
  accounts_[account] = secret;
  return save();
}

int Store::remove(const std::string &account) {
  if (!accounts_.erase(account)) {
    fprintf(stderr, "Error: account %s does not exist.\n", account.c_str());
    return EXIT_FAILURE;
  }
  return save();
}

std::string Store::get(const std::string& account) const {
  std::map<std::string, std::string>::const_iterator it = accounts_.find(
    account);
  return (it != accounts_.end()) ? it -> second : "";
}

int Store::list() const {
  if (accounts_.empty()) {
    fprintf(
      stderr,
      "No accounts stored. Add one with:\n  totp add <account> <secret>\n");
  } else {
    printf("Saved accounts:\n");
    for (const std::pair<std::string, std::string> acct_secret : accounts_)
      printf("  %s\n", acct_secret.first.c_str());
  }
  return EXIT_SUCCESS;
}

void Store::load() {
  std::ifstream file(path_);
  if (!file.is_open())
    return;

  std::string line;
  while (std::getline(file, line)) {
    if (line.empty() || line[0] == '#')
      continue;

    size_t colon_pos = line.find(':');
    if (colon_pos == std::string::npos)
      continue;
    accounts_[line.substr(0, colon_pos)]  = line.substr(colon_pos + 1);
  }
}

int Store::save() const {
  std::ofstream file(path_);
  if (!file.is_open()) {
    fprintf(stderr, "Error: could not write to %s\n", path_.c_str());
    return EXIT_FAILURE;
  }
  for (const std::pair<std::string, std::string> acct_secret : accounts_)
    file << acct_secret.first << ":" << acct_secret.second << "\n";
  return EXIT_SUCCESS;
}
