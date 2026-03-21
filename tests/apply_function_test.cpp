#include "apply_function.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

TEST(ApplyFunctionTest, AppliesTransformSingleThread) {
  std::vector<int> data{1, 2, 3, 4, 5};

  ApplyFunction<int>(data, [](int& value) { value *= 2; }, 1);

  EXPECT_EQ(data, (std::vector<int>{2, 4, 6, 8, 10}));
}

TEST(ApplyFunctionTest, AppliesTransformMultiThread) {
  std::vector<int> data{1, 2, 3, 4, 5, 6, 7, 8};

  ApplyFunction<int>(data, [](int& value) { value += 10; }, 3);

  EXPECT_EQ(data, (std::vector<int>{11, 12, 13, 14, 15, 16, 17, 18}));
}

TEST(ApplyFunctionTest, CapsThreadsByVectorSize) {
  std::vector<int> data{1, 2, 3};

  ApplyFunction<int>(data, [](int& value) { ++value; }, 100);

  EXPECT_EQ(data, (std::vector<int>{2, 3, 4}));
}

TEST(ApplyFunctionTest, HandlesEmptyVector) {
  std::vector<int> data;

  ApplyFunction<int>(data, [](int& value) { ++value; }, 4);

  EXPECT_TRUE(data.empty());
}

TEST(ApplyFunctionTest, WorksWithNonPrimitiveType) {
  std::vector<std::string> data{"a", "b", "c"};

  ApplyFunction<std::string>(data, [](std::string& value) { value += value; }, 2);

  EXPECT_EQ(data, (std::vector<std::string>{"aa", "bb", "cc"}));
}
