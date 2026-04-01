#include "Factory.h"
#include "DecString.h"
#include "SymString.h"

SymString *Factory::CreateSymString(const std::string &id,
                                    const std::string &val) {
  return new SymString(id, val);
}

DecString *Factory::CreateDecString(const std::string &id,
                                    const std::string &val) {
  try {
    return new DecString(id, val);
  } catch (const std::exception &e) {
    std::cerr << "Factory error: " << e.what() << std::endl;
    return nullptr;
  }
}

void Factory::DeleteObject(SymString *obj) {
  if (obj != nullptr) {
    delete obj;
  }
}