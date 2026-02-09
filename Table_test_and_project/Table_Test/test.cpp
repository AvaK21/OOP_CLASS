//Ava Kirkland
#include "pch.h"
#include "Table.hpp"
TEST(TestCaseName, TestName) {
  EXPECT_EQ(1, 1);
  EXPECT_TRUE(true);
}

//template<typename T>
TEST(TestCaseName, testconstructora) {
	Table<int> a(3, 5);
	EXPECT_EQ(a.get_number_of_rows(), 3);
	EXPECT_EQ(a.get_number_of_columns(), 5);
}

TEST(TestAt, TestAtSetAndGet) {
	Table<int> myInts(3, 5);
	myInts.at(1, 2) = 9;
	EXPECT_EQ(9, myInts.at(1, 2));
}

TEST(TestAt, TestOutOfRange) {
	Table<int> myInts(3, 5);
	EXPECT_THROW((myInts.at(10, 10) = 9), std::out_of_range);
}

TEST(TestSize, TestEmpty) {
	Table<int> myInts;
	EXPECT_EQ(myInts.size(), 0);
}

TEST(TestSize, TestWithTwenty) {
	Table<int> myInts(4, 5);
	EXPECT_EQ(myInts.size(), 20);
}