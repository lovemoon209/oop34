

#pragma once
#include <iostream>
#include <string>

class SymString;
class DecString;

class Factory {
public:
  static SymString *CreateSymString(const std::string &id,
                                    const std::string &val);

  static DecString *CreateDecString(const std::string &id,
                                    const std::string &val);

  static void DeleteObject(SymString *obj);
};