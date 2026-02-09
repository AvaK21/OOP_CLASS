//Ava Kirkland
#include "pch.h"
#include "Table.hpp"
#include<exception>
#include <iostream>

template<typename T>
class SumVisitor :public IVisitor<T>
{
public:
	virtual void operator()(T& item)
	{
		sum += item;
	}
	T sum = 0;
};

template<typename T>
class power_of_two_visitor :public IVisitor<T>
{
public:
	virtual void operator()(T& item)
	{
	 item = item * item;
	}
};

template<typename T>
class sum_of_items_times_eachother :public IVisitor<T>
{
public:
	void operator()(T& item)
	{
		sum *= item;
	}
	T sum = 1;
};
TEST(Visitor, pow_of_two) {
	power_of_two_visitor<int> int_power_or_two_visitor;
	Table<int> a(2, 2);
	a.fill_with_number(3);
	a.visit(int_power_or_two_visitor);

	EXPECT_EQ(a.at(0,0), 9);
	EXPECT_EQ(a.at(0, 1), 9);
	EXPECT_EQ(a.at(1, 0), 9);
	EXPECT_EQ(a.at(1, 1), 9);
}
TEST(Visitor, sum_of_items_times_eachother) {
	sum_of_items_times_eachother<int> int_elements_times_eachother;
	Table<int> a(2, 2);
	a.fill_with_number(3);
	a.visit(int_elements_times_eachother);
	EXPECT_TRUE(int_elements_times_eachother.sum == 81);

	sum_of_items_times_eachother<double> double_elements_times_eachother;
	Table<double> d(2, 2);
	d.fill_with_number(4);
	d.visit(double_elements_times_eachother);
	EXPECT_TRUE(double_elements_times_eachother.sum == 256);
}
TEST(Constructor, default_constructor) {
	Table<int> a;
	EXPECT_EQ(a.get_number_of_rows(), 0);
	EXPECT_EQ(a.get_number_of_columns(), 0);
	EXPECT_EQ(a.data(), nullptr);
	EXPECT_EQ(a.size(), 0);
	Table<std::string> b;
	EXPECT_EQ(b.get_number_of_rows(), 0);
	EXPECT_EQ(b.get_number_of_columns(), 0);
	EXPECT_EQ(b.data(), nullptr);
	EXPECT_EQ(b.size(), 0);
}
TEST(Constructor, test_set_size_constructor) {
	Table<int> a(3, 5);
	EXPECT_EQ(a.get_number_of_rows(), 3);
	EXPECT_EQ(a.get_number_of_columns(), 5);
	EXPECT_EQ(a.size(), 15);
	EXPECT_EQ(a.at(0,0), 0);
	Table<std::vector<double>> b(2, 2);
	EXPECT_EQ(b.get_number_of_rows(), 2);
	EXPECT_EQ(b.get_number_of_columns(), 2);
	EXPECT_EQ(b.size(), 4);

	Table<std::string> c(3, 3);
	EXPECT_EQ(c.at(0, 0), "");
}
TEST(Constructor, test_set_size_constructor_invalid_actions) {
	EXPECT_THROW(Table<double> x(-1, 2), std::out_of_range);
	EXPECT_THROW(Table<double> y(2, 0), std::out_of_range);
}
TEST(Move, move_constructor) {
	Table<int> a(3, 5);
	a.at(1, 1) = 3;
	a.at(2, 2) = 2;
	Table<int> b(std::move(a));
	EXPECT_EQ(b.get_number_of_rows(), 3);
	EXPECT_EQ(b.get_number_of_columns(), 5);
	EXPECT_EQ(a.get_number_of_rows(), 0);
	EXPECT_EQ(a.get_number_of_columns(), 0);
	EXPECT_EQ(b.at(1,1), 3);
	EXPECT_EQ(b.at(2,2), 2);
}
TEST(Move, move_assignment) {
	Table<int> a(3, 5);
	a.at(1, 1) = 3;
	a.at(2, 2) = 2;
	Table<int> b = std::move(a);
	EXPECT_EQ(b.get_number_of_rows(), 3);
	EXPECT_EQ(b.get_number_of_columns(), 5);
	EXPECT_EQ(a.get_number_of_rows(), 0);
	EXPECT_EQ(a.get_number_of_columns(), 0);
	EXPECT_EQ(b.at(1, 1), 3);
	EXPECT_EQ(b.at(2, 2), 2);
	Table<int> c(2, 2);
	c.at(0, 0) = 5;
	c = std::move(b);
	EXPECT_EQ(c.get_number_of_rows(), 3);
	EXPECT_EQ(c.get_number_of_columns(), 5);
	EXPECT_EQ(c.at(1, 1), 3);
	EXPECT_EQ(c.at(0, 0), 0);
	EXPECT_THROW(c.at(5, 5), std::out_of_range);
}
TEST(Access, test_data_function) {
	Table<char> c(3, 3);
	c.at(0, 2) = 'a';
	char * d = c.data();
	EXPECT_EQ(*(d + 2), 'a');
}
TEST(Access, at_function_with_bounds) {
	Table<char> c(3, 3);
	c.at(1, 2) = 'g';
	c.at(2, 0) = 'f';
	EXPECT_EQ(c.at(1, 2), 'g');
	EXPECT_EQ(c.at(2, 0), 'f');
}
TEST(Access, at_function_with_const_table) {
	Table<long> s (2,2);
	s.at(0, 0) = 1;
	s.at(0, 1) = 2;
	s.at(1, 0) = 3;
	s.at(1, 1) = 4;
	const Table<long> c(s);
	EXPECT_EQ(c.at(0, 0), 1);
	EXPECT_EQ(c.at(0, 1), 2);
	EXPECT_EQ(c.at(1, 0), 3);
	EXPECT_EQ(c.at(1, 1), 4);
}
TEST(Access, at_invalid_actions) {
	Table<unsigned long> a(2, 2);
	EXPECT_THROW((a.at(2, 1) = 12), std::out_of_range);
	EXPECT_THROW((a.at(1, 3)), std::out_of_range);
	Table<long> empty_table;
	EXPECT_THROW((empty_table.at(0, 10) = 8), std::out_of_range);
	EXPECT_THROW((empty_table.at(3, 7)), std::out_of_range);
}
TEST(Access, at_invalid_acions_with_const_table) {
	Table<long> s(2, 2);
	s.at(0, 0) = 1;
	s.at(0, 1) = 2;
	s.at(1, 0) = 3;
	s.at(1, 1) = 4;
	const Table<long> c(s);

	EXPECT_THROW((c.at(2, 1)), std::out_of_range);
	EXPECT_THROW((c.at(1, 3)), std::out_of_range);
	EXPECT_THROW((c.at(4,4)), std::out_of_range);

	const Table<short> empty_table;
	EXPECT_THROW((empty_table.at(2, 4)), std::out_of_range);
}
TEST(Copy, copy_constructor) {
	Table < std::string > a(3, 5);
	a.at(2, 2) = "hello";
	a.at(1, 1) = "flower";
	Table<std::string> b(a);
	EXPECT_EQ(b.get_number_of_rows(), 3);
	EXPECT_EQ(b.get_number_of_columns(), 5);

	EXPECT_EQ(b.at(2, 2), "hello");
	EXPECT_EQ(b.at(1, 1), "flower");
}
TEST(Copy, copy_assignment) {
	Table < std::string > a(3, 5);
	a.at(2, 2) = "computer engineering";
	a.at(1, 1) = "pink";
	Table<std::string> b = a;
	EXPECT_EQ(b.get_number_of_rows(), 3);
	EXPECT_EQ(b.get_number_of_columns(), 5);
	
	EXPECT_TRUE(a.data()[6] == "pink");
	
	EXPECT_EQ(b.at(2, 2), "computer engineering");
	EXPECT_EQ(b.at(1, 1), "pink");
}
TEST(Row, valid_actions) {
	Table<std::string> v(2, 2);
	v[0][0] = "Good";
	v[0][1] = "Morning";
	v[1][0] = "Everyone";
	EXPECT_EQ(v[0][0], "Good");
	EXPECT_EQ(*(v[1]), "Everyone");
}
TEST(Row, invalid_actions) {
	Table<std::string> v(2, 2);
	v[0][0] = "Good";
	v[0][1] = "Morning";
	v[1][0] = "Everyone";
	EXPECT_THROW((*(v[2])), std::out_of_range);
	Table<int> i;

	EXPECT_THROW(i[2], std::out_of_range);
}
TEST(Row, const_example) {
	Table<std::string> v(2, 2);
	v[0][0] = "Good";
	v[0][1] = "Morning";
	v[1][0] = "Everyone";
	EXPECT_EQ(v[0][0], "Good");
	EXPECT_EQ(*(v[1]), "Everyone");

	const Table<std::string> e(std::move(v));
	EXPECT_EQ(e[0][0], "Good");
}
TEST(Resize, resize) {
	Table<int> test;
	EXPECT_EQ(test.size(), 0);//size
	EXPECT_THROW(test.at(6, 6), std::out_of_range);// now out of bounds one

	test.resize(4, 4);
    test.at(0, 0) = 1;
    test.at(0, 1) = 2;
    test.at(0, 2) = 3;
    test.at(0, 3) = 4;
    test.at(1, 0) = 5;
    test.at(1, 1) = 6;
    test.at(1, 2) = 7;
    test.at(1, 3) = 8;
    test.at(2, 0) = 9;
    test.at(2, 1) = 10;
    test.at(2, 2) = 11;
    test.at(2, 3) = 12;
    test.at(3, 0) = 13;
    test.at(3, 1) = 14;
    test.at(3, 2) = 15;
    test.at(3, 3) = 16;

	EXPECT_EQ(test.get_number_of_rows(), 4);
	EXPECT_EQ(test.get_number_of_columns(), 4);
	EXPECT_EQ(test.size(), 16);
	EXPECT_EQ(test.at(2, 3), 12);
	EXPECT_THROW(test.at(6, 6), std::out_of_range);

	test.resize(5, 5);
	EXPECT_EQ(test.get_number_of_rows(), 5);
	EXPECT_EQ(test.get_number_of_columns(), 5);
	EXPECT_EQ(test.size(),25);
	EXPECT_EQ(test.at(2, 3), 12);
	EXPECT_EQ(test.at(4, 0), 0);
	EXPECT_THROW(test.at(6,6), std::out_of_range);

    test.resize(3, 3);
	EXPECT_EQ(test.get_number_of_rows(), 3);
	EXPECT_EQ(test.get_number_of_columns(), 3);
	EXPECT_EQ(test.size(), 9);
	EXPECT_EQ(test.at(2, 2), 11);
	EXPECT_THROW(test.at(4, 0), std::out_of_range);

    test.resize(4, 2);
	EXPECT_EQ(test.get_number_of_rows(), 4);
	EXPECT_EQ(test.get_number_of_columns(), 2);
	EXPECT_EQ(test.size(), 8);
	EXPECT_EQ(test.at(1, 1), 6); 
	EXPECT_EQ(test.at(3, 0), 0);
	EXPECT_THROW(test.at(4, 0), std::out_of_range);
	EXPECT_THROW(test.resize(3,-1), std::out_of_range);
	EXPECT_THROW(test.resize(0,9), std::out_of_range);
}
TEST(Iterator, Row_major_iterator) {
	Table<int> myInts(3, 4);
	int total = 0;

	myInts.fill_with_number(2);
	for (Table<int>::Row_Major_Iterator i = myInts.row_begin(); i != myInts.row_end(); ++i) {
		total += *i;
	}
	EXPECT_TRUE(total == 24);
	myInts.at(0, 1) = 4;
	Table<int>::Row_Major_Iterator j = myInts.row_begin();
	++j;
	EXPECT_EQ((*j), 4);
	Table<int>::Row_Major_Iterator r = myInts.row_end();
	Table<int>::Row_Major_Iterator b = myInts.row_begin();
	for (--r; r != b ; --r) {
		total += *r;
	}
	total += *r;
	EXPECT_TRUE(total == 50);
}
TEST(Iterator, Column_major_iterator) { 
	Table<int> myInts(3, 4);
	int total = 0;

	myInts.fill_with_number(2);
	for (Table<int>::Column_Major_Iterator i = myInts.column_begin(); i != myInts.column_end(); ++i) {
		total += *i;
	}
	EXPECT_TRUE(total == 24);
	myInts.at(1, 0) = 6;
	Table<int>::Column_Major_Iterator j = myInts.column_begin();
	++j;
	EXPECT_EQ((*j), 6);
	Table<int>::Column_Major_Iterator r = myInts.column_end();
	Table<int>::Column_Major_Iterator b = myInts.column_begin();
	for (--r; r != b; --r) {
		total += *r;
	}
	total += *r;
	EXPECT_TRUE(total == 52);
}
//Provided tests by Dana Steil
TEST(TestAt, TestAtSetAndGet) {
	Table<int> myInts(3, 5);
	myInts.at(1, 2) = 9;
	EXPECT_EQ(9, myInts.at(1, 2));
}
TEST(TestAt, TestOutOfRange) {
	Table<int> myInts(3, 5);
	EXPECT_THROW((myInts.at(10, 10) = 9), std::out_of_range);
	EXPECT_THROW((myInts.at(3, 5)), std::out_of_range);
}
TEST(TestSize, TestEmpty) {
	Table<int> myInts;
	EXPECT_EQ(myInts.size(), 0);
}
TEST(TestSize, TestWithTwenty) {
	Table<int> myInts(4, 5);
	EXPECT_EQ(myInts.size(), 20);
}