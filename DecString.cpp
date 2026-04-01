#include "DecString.h"
#include <algorithm>
#include <stdexcept>

DecString::DecString(const std::string &_id, const std::string &_value)
    : SymString(_id, _value) {
  if (!std::all_of(_value.begin(), _value.end(), ::isdigit)) {
    throw std::invalid_argument("DecString must contain only digits.");
  }
}

void DecString::Display() const {
  std::cout << "ID: " << id << " | Type: DecString | Value: " << value
            << std::endl;
}

void DecString::ShowBin() const {
  unsigned long n = std::stoul(value);
  std::cout << "Binary value of " << id << ": " << std::bitset<16>(n)
            << std::endl;
}

DecString operator+(const DecString &d1, const DecString &d2) {
  unsigned long sum = std::stoul(d1.value) + std::stoul(d2.value);
  return DecString(d1.id + "+" + d2.id, std::to_string(sum));
}