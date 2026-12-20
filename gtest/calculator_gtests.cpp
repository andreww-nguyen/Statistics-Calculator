#include "pch.h"
#include "Calculator.h"
#include "InsufficientData.h"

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

TEST(CalculatorTests, Size)
{
	Calculator calc;
	EXPECT_EQ(calc.size(), 0);

	calc.insert(10.0);
	EXPECT_EQ(calc.size(), 1);

	calc.insertRandom(10, 5, 10);
	EXPECT_EQ(calc.size(), 11);
}

TEST(CalculatorTests, SumsAllElements)
{
	Calculator calc;
	calc.insert(1.1);
	calc.insert(2.2);
	calc.insert(3.3);

	EXPECT_DOUBLE_EQ(calc.sum(), 6.6);
}

TEST(CalculatorTests, SumReturns0ForEmptyDataset)
{
	Calculator calc;
	EXPECT_DOUBLE_EQ(calc.sum(), 0);
}

TEST(CalculatorTests, SumWithNegativeNumbers)
{
	Calculator calc;
	calc.insert(10.0);
	calc.insert(-5);
	calc.insert(-4.5);
	calc.insert(-0.5);

	EXPECT_DOUBLE_EQ(calc.sum(), 0);
}

TEST(CalculatorTests, Mean)
{
	Calculator calc;

	calc.insert(1.2);
	calc.insert(3.2);
	calc.insert(0);

	EXPECT_NEAR(1.47, calc.mean(), 0.01);

	Calculator calc2;
	calc2.insert(4.667);
	EXPECT_DOUBLE_EQ(calc2.mean(), 4.667);

	Calculator calc3;
	calc3.insert(10);
	calc3.insert(-5);
	calc3.insert(-4.5);
	calc3.insert(-0.5);
	EXPECT_DOUBLE_EQ(calc3.mean(), 0);
}

TEST(CalculatorTests, MeanThrowsOnEmptyDataset)
{
	Calculator calc;
	EXPECT_ANY_THROW(calc.mean());
}

TEST(CalculatorTests, MedianThrowsOnEmptyDataset)
{
	Calculator c;
	EXPECT_ANY_THROW(c.median());
}

TEST(CalculatorTests, MedianComputedCorrectlyForOddNumOfElements)
{
	Calculator c;
	c.insert(1.2);
	c.insert(5.4);
	c.insert(3.9);

	EXPECT_DOUBLE_EQ(c.median(), 3.9);

	Calculator c2;
	c2.insert(-10.5);
	c2.insert(-1.5);
	c2.insert(-7.5);

	EXPECT_DOUBLE_EQ(c2.median(), -7.5);

	Calculator c3;
	c3.insert(-5.6);
	c3.insert(4.2);
	c3.insert(-0.5);
	EXPECT_DOUBLE_EQ(c3.median(), -0.5);
}

TEST(CalculatorTests, MedianComputedCorrectlyForEvenNumOfElements)
{
	Calculator c;
	c.insert(1.2);
	c.insert(5.4);
	c.insert(3.9);
	c.insert(6);

	EXPECT_NEAR(4.65, c.median(), 0.01);

	Calculator c2;
	c2.insert(-10.5);
	c2.insert(-1.5);
	c2.insert(-7.5);
	c2.insert(-11.5);

	EXPECT_NEAR(-9, c2.median(), 0.01);

	Calculator c3;
	c3.insert(-5.6);
	c3.insert(4.2);
	c3.insert(-2.5);
	c3.insert(1.2);
	EXPECT_NEAR(-0.65, c3.median(), 0.01);
}

TEST(CalculatorTests, NoModeOnEmptyDataset)
{
	Calculator c;
	Dataset modes = c.modes();

	EXPECT_TRUE(modes.isEmpty());
}

TEST(CalculatorTests, OneModeAtBeginning)
{
	Calculator c;
	c.insert(1.2);
	c.insert(1.2);
	c.insert(3.2);
	c.insert(5.2);

	Dataset modes = c.modes();
	EXPECT_EQ(modes.length(), 1);
	EXPECT_DOUBLE_EQ(modes[0], 1.2);

	Calculator c2;
	c2.insert(1.1);
	Dataset modes2 = c2.modes();
	EXPECT_DOUBLE_EQ(modes2[0], 1.1);
	EXPECT_EQ(modes2.length(), 1);
}

TEST(CalculatorTests, OneModeInMiddle)
{
	Calculator c;
	c.insert(1.2);
	c.insert(3.2);
	c.insert(3.2);
	c.insert(5.2);

	Dataset modes = c.modes();
	EXPECT_EQ(modes.length(), 1);
	EXPECT_DOUBLE_EQ(modes[0], 3.2);
}

TEST(CalculatorTests, OneModeAtEnd)
{
	Calculator c;
	c.insert(1.2);
	c.insert(3.2);
	c.insert(5.2);
	c.insert(5.2);

	Dataset modes = c.modes();
	EXPECT_EQ(modes.length(), 1);
	EXPECT_DOUBLE_EQ(modes[0], 5.2);
}

TEST(CalculatorTests, TieBetweenTwoModes)
{
	Calculator c;
	c.insert(1.2);
	c.insert(1.2);
	c.insert(3.2);
	c.insert(3.2);
	c.insert(5.2);

	Dataset modes = c.modes();
	EXPECT_EQ(modes.length(), 2);
	EXPECT_DOUBLE_EQ(modes[0], 1.2);
	EXPECT_DOUBLE_EQ(modes[1], 3.2);

	Calculator c2;
	c2.insert(1.2);
	c2.insert(1.2);
	c2.insert(3.2);
	c2.insert(5.2);
	c2.insert(5.2);

	Dataset modes2 = c2.modes();
	EXPECT_EQ(modes2.length(), 2);
	EXPECT_DOUBLE_EQ(modes2[0], 1.2);
	EXPECT_DOUBLE_EQ(modes2[1], 5.2);
}

TEST(CalculatorTests, TieBetweenThreeModes)
{
	Calculator c;
	c.insert(1.2);
	c.insert(1.2);
	c.insert(3.2);
	c.insert(3.2);
	c.insert(5.2);
	c.insert(5.2);

	Dataset modes = c.modes();
	EXPECT_EQ(modes.length(), 3);
	EXPECT_DOUBLE_EQ(modes[0], 1.2);
	EXPECT_DOUBLE_EQ(modes[1], 3.2);
	EXPECT_DOUBLE_EQ(modes[2], 5.2);
}