#include "DecString.h"
#include "Factory.h"
#include "SymString.h"
#include <iostream>
#include <string>
#include <vector>

void printMenu() {
  std::cout << "\n МЕНЮ (Варіант 13: SymString -> DecString) \n"
            << "1. Створити SymString (Символьний рядок)\n"
            << "2. Створити DecString (Десятковий рядок)\n"
            << "3. Показати всі об'єкти\n"
            << "4. Виконати ShowBin() для DecString за індексом\n"
            << "5. Додати два об'єкти (operator+)\n"
            << "6. Видалити об'єкт за індексом\n"
            << "0. Вихід\n"
            << "Ваш вибір: ";
}

int main() {
  std::vector<SymString *> objects;
  int choice;
  std::string id, val;

  while (true) {
    printMenu();
    if (!(std::cin >> choice)) {
      std::cin.clear();
      std::cin.ignore(1000, '\n');
      continue;
    }
    if (choice == 0)
      break;

    switch (choice) {
    case 1: {
      std::cout << "Введіть ID: ";
      std::cin >> id;
      std::cout << "Введіть рядок: ";
      std::cin >> val;
      objects.push_back(Factory::CreateSymString(id, val));
      break;
    }
    case 2: {
      std::cout << "Введіть ID: ";
      std::cin >> id;
      std::cout << "Введіть число: ";
      std::cin >> val;
      SymString *ds = Factory::CreateDecString(id, val);
      if (ds)
        objects.push_back(ds);
      break;
    }
    case 3: {
      if (objects.empty()) {
        std::cout << "Список порожній.\n";
      } else {
        for (size_t i = 0; i < objects.size(); ++i) {
          std::cout << "[" << i << "] ";
          objects[i]->Display();
        }
      }
      break;
    }
    case 4: {
      int idx;
      std::cout << "Введіть індекс об'єкта: ";
      std::cin >> idx;
      if (idx >= 0 && (size_t)idx < objects.size()) {
        DecString *ds = dynamic_cast<DecString *>(objects[idx]);
        if (ds)
          ds->ShowBin();
        else
          std::cout << "Цей об'єкт не є DecString!\n";
      } else {
        std::cout << "Невірний індекс!\n";
      }
      break;
    }
    case 5: {
      int i1, i2;
      std::cout << "Введіть два індекси через пробіл: ";
      std::cin >> i1 >> i2;
      if (i1 >= 0 && (size_t)i1 < objects.size() && i2 >= 0 &&
          (size_t)i2 < objects.size()) {
        DecString *d1 = dynamic_cast<DecString *>(objects[i1]);
        DecString *d2 = dynamic_cast<DecString *>(objects[i2]);

        if (d1 && d2) {
          DecString res = *d1 + *d2;
          std::cout << "Результат додавання DecStrings: ";
          res.Display();
        } else {
          SymString res = *objects[i1] + *objects[i2];
          std::cout << "Результат (SymString + SymString): ";
          res.Display();
        }
      } else {
        std::cout << "Невірні індекси!\n";
      }
      break;
    }
    case 6: {
      int idx;
      std::cout << "Введіть індекс для видалення: ";
      std::cin >> idx;
      if (idx >= 0 && (size_t)idx < objects.size()) {
        Factory::DeleteObject(objects[idx]);
        objects.erase(objects.begin() + idx);
        std::cout << "Об'єкт видалено.\n";
      } else {
        std::cout << "Невірний індекс!\n";
      }
      break;
    }
    default:
      std::cout << "Невірний вибір!\n";
      break;
    }
  }

  for (auto obj : objects) {
    Factory::DeleteObject(obj);
  }

  return 0;
}