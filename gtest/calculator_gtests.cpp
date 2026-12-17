#include "pch.h"
#include "Calculator.h"

TEST(CalculatorTests, Min)
{
	Calculator calc;
	calc.insert(5.1);
	calc.insert(5.6);
	EXPECT_DOUBLE_EQ(calc.min(), 5.1);
}

TEST(CalculatorTests, MinThrowsOnEmptyDataset)
{
	Calculator calc;
	EXPECT_ANY_THROW(calc.min());
}

TEST(CalculatorTests, MinChangesWhenInsertingNewMin)
{
	Calculator calc;
	calc.insert(5.1);
	EXPECT_DOUBLE_EQ(calc.min(), 5.1);
	calc.insert(0);
	EXPECT_DOUBLE_EQ(calc.min(), 0);
	calc.insert(-10.5);
	EXPECT_DOUBLE_EQ(calc.min(), -10.5);
}

TEST(CalculatorTests, Max)
{
	Calculator calc;
	calc.insert(10.4);
	calc.insert(6.4);
	EXPECT_DOUBLE_EQ(calc.max(), 10.4);
}

TEST(CalculatorTests, MaxChangesWhenInsertingNewMax)
{
	Calculator calc;
	calc.insert(6.4);
	EXPECT_DOUBLE_EQ(calc.max(), 6.4);
	calc.insert(10.4);
	EXPECT_DOUBLE_EQ(calc.max(), 10.4);
}

TEST(CalculatorTests, MaxThrowsOnEmptyDataset)
{
	Calculator calc;
	EXPECT_ANY_THROW(calc.max());
}

TEST(CalculatorTests, MaxAndMinSameOnOneElementDataset)
{
	Calculator calc;
	calc.insert(6.4);
	EXPECT_DOUBLE_EQ(calc.min(), 6.4);
	EXPECT_DOUBLE_EQ(calc.min(), calc.max());
}

TEST(CalculatorTests, RangeComputedCorrectly)
{
	Calculator calc;
	calc.insert(1);
	calc.insert(4.2);
	EXPECT_DOUBLE_EQ(calc.range(), 3.2);
}

TEST(CalculatorTests, RangeChangesWhenNewMinInserted)
{
	Calculator calc;
	calc.insert(1);
	calc.insert(4.2);
	EXPECT_DOUBLE_EQ(calc.range(), 3.2);
	calc.insert(-1);
	EXPECT_DOUBLE_EQ(calc.range(), 5.2);
}

TEST(CalculatorTests, Range0WhenMinAndMaxSame)
{
	Calculator calc;
	calc.insert(1);
	EXPECT_DOUBLE_EQ(calc.range(), 0);
}

TEST(CalculatorTests, RangeThrowsOnEmptyDataset)
{
	Calculator calc;
	EXPECT_ANY_THROW(calc.range());
}