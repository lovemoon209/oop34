#pragma once
#include <iostream>
#include <string>

class SymString {
protected:
  std::string id;
  std::string value;

public:
  SymString(const std::string &_id, const std::string &_value);
  virtual ~SymString() = default;

  std::string getId() const { return id; }
  std::string getValue() const { return value; }

  virtual void Display() const;

  friend SymString operator+(const SymString &s1, const SymString &s2);
};