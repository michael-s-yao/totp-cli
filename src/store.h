// Copyright 2026 Michael Yao @michael-s-yao
#pragma once

#include <map>
#include <string>

class Store {
 public:
  Store();
  explicit Store(const std::string& path);
  int add(const std::string& account, const std::string& secret);
  int modify(const std::string& account, const std::string& secret);
  int remove(const std::string& account);
  std::string get(const std::string& account) const;
  int list() const;

 private:
  std::string path_;
  std::map<std::string, std::string> accounts_;
  void load();
  int save() const;
};
