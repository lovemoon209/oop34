#include "SymString.h"

SymString::SymString(const std::string &_id, const std::string &_value)
    : id(_id), value(_value) {}

void SymString::Display() const {
  std::cout << "ID: " << id << " | Type: SymString | Value: " << value
            << std::endl;
}

SymString operator+(const SymString &s1, const SymString &s2) {
  return SymString(s1.id + "_" + s2.id, s1.value + s2.value);
}