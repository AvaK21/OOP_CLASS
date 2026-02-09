#include "pch.h"
#include "..\TESTING_UNIT_TESTS\Header.h"
//Tstcasename - the name of that test (usually function that you are testing
//Testname - type of arameters or how you are testing it
TEST(TestCaseName, TestName) {
  EXPECT_EQ(1, 1);
  EXPECT_TRUE(true);
}

TEST(TestCaseName, Testadd) {
	EXPECT_EQ(add(1, 1), 2);
	EXPECT_TRUE(true);
}

TEST(TestCaseName, Testsubtract) {
	EXPECT_EQ(subtract(15,5), 10);
	EXPECT_TRUE(true);
}