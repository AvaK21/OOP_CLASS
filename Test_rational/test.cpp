//Ava Kirkland - OOP Rational Project
#include "pch.h"
#include "..\Rational_OOP_Project\rational.hpp"
#include <sstream>
#include <iostream>
#include <string>

//[DefaultCtor] 
TEST(DefaultCtor, test_default_values) {
	Rational r;
	EXPECT_EQ(r.num(), 0);

	EXPECT_EQ(r.den(), 1);
}

// [ValueCtor]
TEST(ValueCtor, test_Value_Constructor_3_5) {
	Rational r1{ 3,5 };
	EXPECT_EQ(r1.num(), 3);

	EXPECT_EQ(r1.den(), 5);
}
TEST(ValueCtor, test_Value_Constructor_with_negative_in_denominator) {
	Rational r1{ 6, -7 };
	EXPECT_EQ(r1.num(), -6);

	EXPECT_EQ(r1.den(), 7);
}
TEST(ValueCtor, test_Value_Constructor_with_negatives) {
	Rational r1{ -70, -7 };
	EXPECT_EQ(r1.num(), 10);

	EXPECT_EQ(r1.den(), 1);
}
TEST(ValueCtor, test_reduce_27_72) {
	Rational r1{ 27,72 };
	EXPECT_EQ(r1.num(), 3);

	EXPECT_EQ(r1.den(), 8);
}
TEST(ValueCtor, test_reduce_12_8) {
	Rational r1 = { 12,8 };
	EXPECT_EQ(r1.num(), 3);

	EXPECT_EQ(r1.den(), 2);
}
TEST(ValueCtor, denominator_is_0) {

	EXPECT_THROW((Rational{ 3,0 }), std::domain_error);
}
TEST(ValueCtor, test_reduce_to_1) {
	Rational r1{ 5,5 };
	EXPECT_EQ(r1.num(), 1);

	EXPECT_EQ(r1.den(), 1);
}
TEST(ValueCtor, negative_in_denominator) {
	Rational r1{ 4,-5 };
	EXPECT_EQ(r1.num(), -4);

	EXPECT_EQ(r1.den(), 5);
}
TEST(ValueCtor, negative_in_numerator) {
	Rational r1{ -9,18 };
	EXPECT_EQ(r1.num(), -1);

	EXPECT_EQ(r1.den(), 2);
}
TEST(ValueCtor, negative_in_denominator_and_numerator) {
	Rational r1{ -20,-5 };
	EXPECT_EQ(r1.num(), 4);

	EXPECT_EQ(r1.den(), 1);
}

//[Setters]
TEST(Setters, test_getters) {
	Rational r1{ 5,8 };
	EXPECT_EQ(r1.num(), 5);

	EXPECT_EQ(r1.den(), 8);
}
TEST(Setters, numerator_setter_to_1_1) {
	Rational r1{ 5,8 };
	r1.num(8);
	EXPECT_EQ(r1.num(), 1);

	EXPECT_EQ(r1.den(), 1);
}
TEST(Setters, set_to_negative_7_8) {
	Rational r1;
	r1.num(-7);
	r1.den(8);
	EXPECT_EQ(r1.num(), -7);

	EXPECT_EQ(r1.den(), 8);
}
TEST(Setters, set_denominator_to_0) {
	Rational r1{ 5,8 };

	EXPECT_THROW((r1.den(0)), std::domain_error);
}
TEST(Setters, set_to_1_negative_12) {
	Rational r1;
	r1.num(1);
	r1.den(-12);
	EXPECT_EQ(r1.num(), -1);

	EXPECT_EQ(r1.den(), 12);
}
TEST(Setters, set_denominator_to_5) {
	Rational r1;
	r1.den(5);
	EXPECT_EQ(r1.num(), 0);

	EXPECT_EQ(r1.den(), 1);
}

//[MathOps]  binary + - * /  and unary -
TEST(MathOps, unary) {
	Rational r = { 9,3 };
	Rational t;
	t = -r;
	EXPECT_EQ(t.num(), -3);

	EXPECT_EQ(t.den(), 1);
}
TEST(MathOps, add_two_rationals) {
	Rational r = { 7,15 };
	Rational s = {3,4};
	Rational t;
	t = s + r;
	EXPECT_EQ(t.num(), 73);

	EXPECT_EQ(t.den(), 60);
}
TEST(MathOps, add_rational_and_literal) {
	Rational r = { 1,3 };
	Rational t;
	t = 2 + r;
	EXPECT_EQ(t.num(), 7);

	EXPECT_EQ(t.den(), 3);
}
TEST(MathOps, add_negative_rations) {
	Rational r = { -1,3 };
	Rational t = { -4,3 };
	Rational s;
	s = r + t;
	EXPECT_EQ(s.num(), -5);

	EXPECT_EQ(s.den(), 3);
}
TEST(MathOps, add_positive_and_negative_rationals) {
	Rational r = { -1,3 };
	Rational t = { 4,3 };
	Rational s;
	s = r + t;
	EXPECT_EQ(s.num(), 1);

	EXPECT_EQ(s.den(), 1);
}
TEST(MathOps, add_literals) {
	Rational t;
	t = 2 + 4;
	EXPECT_EQ(t.num(), 6);

	EXPECT_EQ(t.den(), 1);
}
TEST(MathOps, subtract_rationals_to_get_0) {
	Rational r{ 3,2 };
	Rational t;
	t = r - r;
	EXPECT_EQ(t.num(), 0);

	EXPECT_EQ(t.den(), 1);
}
TEST(MathOps, subtract_positive_and_negative_rationals) {
	Rational r{ 3,2 };
	Rational s{ -5,2 };
	Rational t;
	t = s - r;
	EXPECT_EQ(t.num(), -4);

	EXPECT_EQ(t.den(), 1);

	t = r - s;
	EXPECT_EQ(t.num(), 4);

	EXPECT_EQ(t.den(), 1);
}
TEST(MathOps, subtract_negative_rationals) {
	Rational r{ -7,2 };
	Rational s{ -5,2 };
	Rational t;
	t = s - r;
	EXPECT_EQ(t.num(), 1);

	EXPECT_EQ(t.den(), 1);

	t = r - s;
	EXPECT_EQ(t.num(), -1);

	EXPECT_EQ(t.den(), 1);
}
TEST(MathOps, subtract_rationals) {
	Rational r{ 3,2 };
	Rational s{ 1,3 };
	Rational t;
	t = s - r;
	EXPECT_EQ(t.num(), -7);

	EXPECT_EQ(t.den(), 6);
}
TEST(MathOps, subtract_rational_and_literal) {
	Rational r{ 3,2 };
	Rational t;
	t = 6 - r;
	EXPECT_EQ(t.num(), 9);

	EXPECT_EQ(t.den(), 2);
}
TEST(MathOps, subtract_literals) {
	Rational t;
	t = 9 - 4;
	EXPECT_EQ(t.num(), 5);

	EXPECT_EQ(t.den(), 1);
}
TEST(MathOps, subtract_negative_literals) {
	Rational t;
	t = (-9) - (-4);
	EXPECT_EQ(t.num(), -5);

	EXPECT_EQ(t.den(), 1);
}
TEST(MathOps, multiply_rationals) {
	Rational r{ 4,6 };
	Rational s{ 3,5 };
	Rational t;
	t = r * s;
	EXPECT_EQ(t.num(), 2);

	EXPECT_EQ(t.den(), 5);
}
TEST(MathOps, multiply_rational_by_0) { // CHECK 0 * r
	Rational r{ 4,6 };
	Rational t;
	t = 0 * r;
	EXPECT_EQ(t.num(), 0);

	EXPECT_EQ(t.den(), 1);
}
TEST(MathOps, multiply_rational_positive_and_negative) { 
	Rational r{ 4,6 };
	Rational s{ -1,2 };
	Rational t;
	t = r * s;
	EXPECT_EQ(t.num(), -1);

	EXPECT_EQ(t.den(), 3);
}
TEST(MathOps, multiply_rational_and_literal) {
	Rational r{ 3,2 };
	Rational t;
	t = 4 * r;
	EXPECT_EQ(t.num(), 6);

	EXPECT_EQ(t.den(), 1);
}
TEST(MathOps, multiply_literals) {
	Rational t;
	t = 12 * 8;
	EXPECT_EQ(t.num(), 96);

	EXPECT_EQ(t.den(), 1);
}
TEST(MathOps, divide_rationals) {
	Rational r{ 5,8 };
	Rational s{ 1,3 };
	Rational t;
	t = s / r;
	EXPECT_EQ(t.num(), 8);

	EXPECT_EQ(t.den(), 15);
}
TEST(MathOps, divide_0_by_rational) {
	Rational r{ 1,8 };
	Rational t;
	t = 0 / r;
	EXPECT_EQ(t.num(), 0);

	EXPECT_EQ(t.den(), 1);
}
TEST(MathOps, divide_rational_by_0) {
	Rational r{ 35,5};

	Rational t;
	EXPECT_THROW((t = r/0), std::domain_error);
}
TEST(MathOps, divide_literal_by_rational) {
	Rational r{ 7,9 };
	Rational t;
	t = 5 / r;
	EXPECT_EQ(t.num(), 45);

	EXPECT_EQ(t.den(), 7);
}

//[MathAssignOps]   +=,-=,*=,/-, pre and post ++, --;

TEST(MathAssignOps, plus_equal_with_a_rational) {
	Rational r{ 7,9 };
	Rational s{ 3,5 };
	r += s;
	
	EXPECT_EQ(r.num(), 62);

	EXPECT_EQ(r.den(), 45);
}
TEST(MathAssignOps, plus_equal_with_a_literal) {
	Rational r{ 10,5 };
	r += 2;

	EXPECT_EQ(r.num(), 4);

	EXPECT_EQ(r.den(), 1);
}
TEST(MathAssignOps, minus_equal_with_a_rational) {
	Rational r{ 10,5 };
	Rational s{ 29,9 };
	r -= s;

	EXPECT_EQ(r.num(), -11);

	EXPECT_EQ(r.den(), 9);
}
TEST(MathAssignOps, minus_equal_to_get_0_with_a_literal) {
	Rational r{ 10,5 };
	r -= 2;

	EXPECT_EQ(r.num(), 0);

	EXPECT_EQ(r.den(), 1);
}
TEST(MathAssignOps, times_equal_with_a_rational) {
	Rational r{ 2,9 };
	Rational s{ 2,3 };
	r *= s;

	EXPECT_EQ(r.num(), 4);

	EXPECT_EQ(r.den(), 27);
}
TEST(MathAssignOps, times_equal_with_a_literal) {
	Rational r{ 2,4 };
	r *= 5;

	EXPECT_EQ(r.num(), 5);

	EXPECT_EQ(r.den(), 2);
}
TEST(MathAssignOps, times_equal_with_rationals_to_get_1) {
	Rational r{ 2,4 };
	Rational s{ 4,2 };
	r *= s;

	EXPECT_EQ(r.num(), 1);
	EXPECT_EQ(r.den(), 1);

}
TEST(MathAssignOps, times_equal_with_0) {
	Rational r{ 2,4 };
	r *= 0;

	EXPECT_EQ(r.num(), 0);

	EXPECT_EQ(r.den(), 1);
}
TEST(MathAssignOps, divide_equal_with_a_rational) {
	Rational r{ 3,8 };
	Rational s{ 4,9 };
	r /= s;

	EXPECT_EQ(r.num(), 27);

	EXPECT_EQ(r.den(), 32);
}
TEST(MathAssignOps, divide_equal_with_1) {
	Rational r{ 3,8 };
	r /= 1;

	EXPECT_EQ(r.num(), 3);

	EXPECT_EQ(r.den(), 8);
}
TEST(MathAssignOps, divide_equal_with_a_literal) {
	Rational r{ 4,5 };
	r /= 3;

	EXPECT_EQ(r.num(), 4);

	EXPECT_EQ(r.den(), 15);
}
TEST(MathAssignOps, divide_equal_by_0) {
	Rational r{ 4,5 };

	EXPECT_THROW((r /= 0), std::domain_error);
}
TEST(MathAssignOps, divide_equal_0_by_a_rational) {
	Rational a;
	Rational r{ 4,5 };
	a /= r;

	EXPECT_EQ(a.num(), 0);

	EXPECT_EQ(a.den(), 1);
}

TEST(MathAssignOps, test_preincrement) {
	Rational r{ 9,2 };

	EXPECT_EQ(++r, (Rational{11,2}));

	EXPECT_EQ(r.num(), 11);

	EXPECT_EQ(r.den(), 2);
}
TEST(MathAssignOps, test_postincrement) {
	Rational r{5,2 };

	EXPECT_EQ(r++, (Rational{ 5,2 }));

	EXPECT_EQ(r.num(), 7);

	EXPECT_EQ(r.den(), 2);
}
TEST(MathAssignOps, test_predecement) {
	Rational r{ 5,2 };

	EXPECT_EQ(--r, (Rational{ 3,2 }));

	EXPECT_EQ(r.num(), 3);

	EXPECT_EQ(r.den(), 2);
}
TEST(MathAssignOps, test_postdecement) {
	Rational r{ 3,2 };

	EXPECT_EQ(r--, (Rational{ 3,2 }));

	EXPECT_EQ(r.num(), 1);

	EXPECT_EQ(r.den(), 2);
}
TEST(MathAssignOps, test_postdecement_to_get_0) {
	Rational r{ 2,2 };

	EXPECT_EQ(r--, (Rational{ 1,1 }));

	EXPECT_EQ(r.num(), 0);

	EXPECT_EQ(r.den(), 1);
}

// [CompareOp]  ==, !=, <, >, <=, >=

TEST(CompareOp, test_compare_equal_equal) {
	Rational a;
	Rational r{ 8,9 };

	EXPECT_EQ(a == r, false);
	
	a = Rational{ 8,9 };
	EXPECT_EQ(a == r, true);

	EXPECT_EQ(a == a, true);
}

TEST(CompareOp, test_compare_equal_equal_to_literal) {
	Rational r{ 15,5 };

	EXPECT_EQ((r == 2), false);

	EXPECT_EQ((r == 3), true);
}
TEST(CompareOp, test_compare_not_equal) {
	Rational a;
	Rational r{ 8,9 };

	EXPECT_EQ((a != r), true);

	a = Rational{ 8,9 };
	EXPECT_EQ((a != r), false);
}
TEST(CompareOp, test_compare_not_equal_with_a_literal) {
	Rational r{ 6,3 };

	EXPECT_EQ((r != 3), true);

	EXPECT_EQ((r != 2), false);
	
}
TEST(CompareOp, test_compare_lesser_than) {
	Rational r{ 2,5 };
	Rational s{ 16,10 };

	EXPECT_EQ((r < s), true);

	EXPECT_EQ((s < r), false);
	
	EXPECT_EQ((s < s), false);
}
TEST(CompareOp, test_compare_lesser_than_with_rational_and_literals) {
	Rational r{ 7,14 };

	EXPECT_EQ((r < (Rational)(3.5)), true);

	EXPECT_EQ((r < -1), false);

	EXPECT_EQ((r < -3), false);
}

TEST(CompareOp, test_compare_greater_than) {
	Rational r{ 3,5 };
	Rational s{ 4,5 };

	EXPECT_EQ((s > r), true);

	EXPECT_EQ((r > s), false);
}
TEST(CompareOp, test_compare_greater_than_with_rational_and_literals) {
	Rational r{ 7,10 };

	EXPECT_EQ((3 > r), true);

	EXPECT_EQ((r > 2), false);
}

TEST(CompareOp, test_compare_less_or_equal_to) {
	Rational r{ 1,5 };
	Rational s{ 6,7 };

	EXPECT_EQ((r <= s), true);

	EXPECT_EQ((s <= s), true);

	EXPECT_EQ((s <= r), false);
}

TEST(CompareOp, test_compare_lesser_than_or_equal_to_with_rational_and_literals) {
	Rational r{ 16,4 };

	EXPECT_EQ((1 <= r), true);

	EXPECT_EQ((4 <= r), true); 

	EXPECT_EQ((r <= 0), false);
}
TEST(CompareOp, test_compare_greater_or_equal_to) {
	Rational r{ 2,3 };
	Rational s{ 6,5 };

	EXPECT_EQ((s >= r), true);

	EXPECT_EQ((s >= s), true);

	EXPECT_EQ((r >= s), false);
}
TEST(CompareOp, test_compare_greater_than_or_equal_to_with_rational_and_literals) {
	Rational r{ 15,10 };

	EXPECT_EQ((5 >= r), true);

	EXPECT_EQ(( r >=  1), true);

	EXPECT_EQ((r >= 4), false);	
}

//[ConvetOps]     convert a double to a rational,   convert int and double
TEST(ConvertOps, test_double) {
	Rational r{ 35,10 };

	EXPECT_EQ(((double)r), 3.5);
}
TEST(ConvertOps, test_int) {
	Rational r{ 7,4 };

	EXPECT_EQ(((int)r), 1);
}
TEST(ConvertOps, test_double_constructor) {
	double d = 2.25;

	EXPECT_EQ(((Rational)d), (Rational{9,4}));
}

//[IoOps] << and >>
TEST(IoOps, test_stream_insertion) {
	std::string expected_result = "3/2";
	Rational r{ 15,10 };
	std::ostringstream out;
	out << r;
	EXPECT_EQ((out.str()), expected_result);
}
TEST(IoOps, test_stream_insertion_with_negative_rational) {
	std::string expected_result = "-3/4";
	Rational r{ -3,4 };
	std::ostringstream out;
	out << r;
	EXPECT_EQ((out.str()), expected_result);
}
TEST(IoOps, test_stream_extraction) {
	Rational expected_result(9, 7);
	Rational result;
	std::istringstream in("9/7");
	in >> result;
	EXPECT_EQ(result, expected_result);
}
TEST(IoOps, test_stream_extraction_with_negative_ratioinal) {
	Rational expected_result(-2,4 );
	Rational result;
	std::istringstream in("-1/2");
	in >> result;
	EXPECT_EQ(result, expected_result);
}