#pragma once
#include "SymString.h"
#include <bitset>

class DecString : public SymString {
public:
  DecString(const std::string &_id, const std::string &_value);

  void Display() const override;
  void ShowBin() const;

  friend DecString operator+(const DecString &d1, const DecString &d2);
};