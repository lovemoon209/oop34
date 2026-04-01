#include "DecString.h"
#include "SymString.h"
#include <gtest/gtest.h>
#include <sstream>

// --- Тести для SymString ---

TEST(SymStringTest, ConstructorAndGetters) {
  SymString s("id1", "hello");
  EXPECT_EQ(s.getId(), "id1");
  EXPECT_EQ(s.getValue(), "hello");
}

TEST(SymStringTest, ConcatenationOperator) {
  SymString s1("a", "Hello");
  SymString s2("b", "World");
  SymString res = s1 + s2;

  EXPECT_EQ(res.getValue(), "HelloWorld");
  EXPECT_EQ(res.getId(), "a_b"); // Перевірка формату ID при конкатенації
}

// --- Тести для DecString ---

TEST(DecStringTest, ValidConstructor) {
  // Перевірка, що конструктор приймає рядок з цифр
  EXPECT_NO_THROW(DecString("d1", "12345"));
}

TEST(DecStringTest, InvalidConstructorThrows) {
  // Перевірка, що конструктор викидає виняток, якщо є не цифри
  EXPECT_THROW(DecString("d2", "123a45"), std::invalid_argument);
}

TEST(DecStringTest, AdditionOperator) {
  DecString d1("n1", "10");
  DecString d2("n2", "20");
  DecString res = d1 + d2;

  EXPECT_EQ(res.getValue(), "30"); // 10 + 20 = 30
  EXPECT_EQ(res.getId(), "n1+n2");
}

TEST(DecStringTest, ShowBinOutput) {
  DecString d("bin_test", "10");

  // Перехоплення стандартного виводу для перевірки ShowBin()
  std::stringstream buffer;
  std::streambuf *old = std::cout.rdbuf(buffer.rdbuf());

  d.ShowBin();

  std::string output = buffer.str();
  // 10 у двійковій системі (16 біт) це 0000000000001010
  EXPECT_TRUE(output.find("0000000000001010") != std::string::npos);

  std::cout.rdbuf(old);
}

// --- Тести Поліморфізму ---

TEST(PolymorphismTest, VirtualDisplay) {
  SymString *basePtr = new DecString("poly", "100");

  std::stringstream buffer;
  std::streambuf *old = std::cout.rdbuf(buffer.rdbuf());

  basePtr->Display(); // Має викликатися DecString::Display

  std::string output = buffer.str();
  EXPECT_TRUE(output.find("Type: DecString") != std::string::npos);

  std::cout.rdbuf(old);
  delete basePtr;
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}