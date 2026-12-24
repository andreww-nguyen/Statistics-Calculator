#include "pch.h"
#include "Calculator.h"
#include "InsufficientData.h"

#include <iostream>

TEST(CalculatorTests, GetConfiguration)
{
	Calculator c;
	EXPECT_EQ(Config::Population, c.getConfig());
}

TEST(CalculatorTests, SetConfiguration)
{
	Calculator c;
	c.setConfig(Config::Sample);

	EXPECT_EQ(Config::Sample, c.getConfig());
}

TEST(CalculatorTests, InsertionOperatorConfig)
{
	Calculator c;
	std::stringstream out;
	out << c.getConfig();

	EXPECT_EQ(out.str(), "Population\n");

	c.setConfig(Config::Sample);
	out.str("");
	out << c.getConfig();
	EXPECT_EQ(out.str(), "Sample\n");
}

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

TEST(CalculatorTests, VarianceThrowsOnEmptyPopulation)
{
	Calculator c;
	EXPECT_ANY_THROW(c.standard_deviation());
}

TEST(CalculatorTests, VarianceWorksOnOnePopulation)
{
	Calculator c;
	c.insert(1.2);
	EXPECT_DOUBLE_EQ(0, c.standard_deviation());
}

TEST(CalculatorTests, VarianceWorksOnMultiplePopulation)
{
	Calculator c;
	c.insert(1.2);
	c.insert(5.4);
	c.insert(10.7);
	c.insert(13.6);

	EXPECT_NEAR(22.8368, c.variance(), 0.0001);
}

TEST(CalculatorTests, VarianceThrowsOnEmptySample)
{
	Calculator c;
	c.setConfig(Config::Sample);

	EXPECT_ANY_THROW(c.variance());
}

TEST(CalculatorTests, VarianceThrowsOnOneSample)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(1.2);

	EXPECT_ANY_THROW(c.variance());
}

TEST(CalculatorTests, VarianceWorksOnMultipleSample)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(1.2);
	c.insert(2.2);

	EXPECT_NEAR(0.5, c.variance(), 0.01);

	Calculator c2;
	c2.setConfig(Config::Sample);
	c2.insert(1.2);
	c2.insert(3.6);
	c2.insert(7.4);
	c2.insert(10.5);
	c2.insert(18.3);

	EXPECT_NEAR(44.525, c2.variance(), 0.001);
}

TEST(CalculatorTests, StandardDeviationThrowsOnEmptyPopulation)
{
	Calculator c;
	EXPECT_ANY_THROW(c.standard_deviation());
}

TEST(CalculatorTests, StandardDeviationWorksOnOnePopulation)
{
	Calculator c;
	c.insert(1.2);
	EXPECT_DOUBLE_EQ(0, c.standard_deviation());
}

TEST(CalculatorTests, StandardDeviationWorksOnMultiplePopulation)
{
	Calculator c;
	c.insert(1.2);
	c.insert(5.4);
	c.insert(10.7);
	c.insert(13.6);

	EXPECT_NEAR(4.7787, c.standard_deviation(), 0.0001);
}

TEST(CalculatorTests, StandardDeviationThrowsOnEmptySample)
{
	Calculator c;
	c.setConfig(Config::Sample);
	EXPECT_ANY_THROW(c.standard_deviation());
}

TEST(CalculatorTests, StandardDeviationThrowsOnOneSample)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(1.2);
	EXPECT_ANY_THROW(c.standard_deviation());
}

TEST(CalculatorTests, StandardDeviationWorksOnMultipleSample)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(1.2);
	c.insert(2.2);

	EXPECT_NEAR(0.7071, c.standard_deviation(), 0.0001);

	Calculator c2;
	c2.setConfig(Config::Sample);
	c2.insert(1.2);
	c2.insert(3.6);
	c2.insert(7.4);
	c2.insert(10.5);
	c2.insert(18.3);

	EXPECT_NEAR(6.6727, c2.standard_deviation(), 0.0001);
}

TEST(CalculatorTests, MidRangeThrowsOnEmpty)
{
	Calculator c;
	EXPECT_ANY_THROW(c.midrange());
}

TEST(CalculatorTests, MidRangeComputesCorrectly)
{
	Calculator c;
	c.insert(1.2);
	c.insert(3.6);
	c.insert(7.4);
	c.insert(10.5);
	c.insert(18.3);

	EXPECT_DOUBLE_EQ(c.midrange(), 9.75);
	c.setConfig(Config::Sample);
	EXPECT_DOUBLE_EQ(c.midrange(), 9.75);

	Calculator c2;
	c2.insert(1.2);
	EXPECT_DOUBLE_EQ(c2.midrange(), 1.2);
}

TEST(CalculatorTests, QuartilesThrowsOnSizeBelowThree)
{
	Calculator c;
	EXPECT_ANY_THROW(c.quartiles());
	c.insert(1.2);
	EXPECT_ANY_THROW(c.quartiles());
	c.insert(5.2);
	EXPECT_ANY_THROW(c.quartiles());
}

TEST(CalculatorTests, QuartilesComputedCorrectlyForOddSize)
{
	Calculator c;
	c.insert(1);
	c.insert(2);
	c.insert(3);

	Dataset quartiles = c.quartiles();
	EXPECT_DOUBLE_EQ(quartiles[0], 1);
	EXPECT_DOUBLE_EQ(quartiles[1], 3);

	Calculator c2;
	c2.insert(1);
	c2.insert(2);
	c2.insert(3);
	c2.insert(4);
	c2.insert(5);
	Dataset quartiles2 = c2.quartiles();
	EXPECT_DOUBLE_EQ(quartiles2[0], 1.5);
	EXPECT_DOUBLE_EQ(quartiles2[1], 4.5);
}

TEST(CalculatorTests, QuartilesWorkWithMixOfNegativeAndPositiveOddSize)
{
	Calculator c;
	c.insert(-6.5);
	c.insert(-4.3);
	c.insert(-1.3);
	c.insert(6.9);
	c.insert(19.5);

	Dataset quartiles = c.quartiles();
	EXPECT_DOUBLE_EQ(quartiles[0], -5.4);
	EXPECT_DOUBLE_EQ(quartiles[1], 13.2);
}

TEST(CalculatorTests, QuartileWorkOnEvenSize)
{
	Calculator c;
	c.insert(1.2);
	c.insert(5.2);
	c.insert(6.4);
	c.insert(10.5);

	Dataset quartiles = c.quartiles();
	EXPECT_DOUBLE_EQ(quartiles[0], 3.2);
	EXPECT_DOUBLE_EQ(quartiles[1], 8.45);

	Calculator c2;
	c2.insert(1.2);
	c2.insert(5.2);
	c2.insert(6.4);
	c2.insert(10.5);
	c2.insert(13.6);
	c2.insert(29.5);

	Dataset quartiles2 = c2.quartiles();
	EXPECT_DOUBLE_EQ(quartiles2[0], 5.2);
	EXPECT_DOUBLE_EQ(quartiles2[1], 13.6);
}

TEST(CalculatorTests, QuartileWorksOnMixNegativeAndPositiveEvenSize)
{
	Calculator c2;
	c2.insert(-30.1);
	c2.insert(-27.5);
	c2.insert(-15.4);
	c2.insert(-5.4);
	c2.insert(1.2);
	c2.insert(5.2);
	c2.insert(6.4);
	c2.insert(10.5);
	c2.insert(13.6);
	c2.insert(29.5);

	Dataset quartiles2 = c2.quartiles();
	EXPECT_DOUBLE_EQ(quartiles2[0], -15.4);
	EXPECT_DOUBLE_EQ(quartiles2[1], 10.5);
}

TEST(CalculatorTests, OutliersThrowsOnSizeBelow3)
{
	Calculator c;
	EXPECT_ANY_THROW(c.outliers());

	c.insert(1.2);
	EXPECT_ANY_THROW(c.outliers());

	c.insert(3.2);
	EXPECT_ANY_THROW(c.outliers());
}

TEST(CalculatorTests, OutliersFoundBelowLowerFence)
{
	Calculator c;

	c.insert(-50);
	c.insert(-10.4);
	c.insert(-5.4);
	c.insert(-3.1);
	c.insert(0.1);
	c.insert(3.2);
	c.insert(7.9);
	c.insert(10.2);

	std::set<double> o = c.outliers();
	auto it = o.begin();
	EXPECT_DOUBLE_EQ(*it, -50);
	it++;
	EXPECT_EQ(it, o.end());
}

TEST(CalculatorTests, OutliersFoundAboveUpperFence)
{
	Calculator c;
	c.insert(-10.4);
	c.insert(-5.4);
	c.insert(-3.1);
	c.insert(0.1);
	c.insert(3.2);
	c.insert(7.9);
	c.insert(10.2);
	c.insert(50);

	std::set<double> o = c.outliers();
	auto it = o.begin();
	EXPECT_DOUBLE_EQ(*it, 50);
	it++;
	EXPECT_EQ(it, o.end());
}

TEST(CalculatorTests, OutliersFoundAboveAndBelowFences)
{
	Calculator c;
	c.insert(-33.326);
	c.insert(-10.4);
	c.insert(-5.4);
	c.insert(-3.1);
	c.insert(0.1);
	c.insert(3.2);
	c.insert(7.9);
	c.insert(10.2);
	c.insert(34.476);

	// lower fence = -33.325
	// upper fence = 34.475

	std::set<double> o = c.outliers();
	auto it = o.begin();
	EXPECT_DOUBLE_EQ(*it, -33.326);
	it++;
	EXPECT_DOUBLE_EQ(*it, 34.476);
	it++;
	EXPECT_EQ(it, o.end());
}

TEST(CalculatorTests, SumOfSquaresOnEmptyDatasetThrows)
{
	Calculator c;
	EXPECT_ANY_THROW(c.sum_of_squared_differences());
}

TEST(CalculatorTests, SumofSquaresOfOneElementIsZero)
{
	Calculator c;
	c.insert(1.2);
	EXPECT_DOUBLE_EQ(0, c.sum_of_squared_differences());
}

TEST(CalculatorTests, SumOfSquaresOnNegativeValues)
{
	Calculator c;
	c.insert(-1.4);
	c.insert(-1.6);

	EXPECT_NEAR(0.02, c.sum_of_squared_differences(), 0.001);
}

TEST(CalculatorTests, SumOfSquaresOnPositiveValues)
{
	Calculator c;
	c.insert(0.1);
	c.insert(3.2);
	c.insert(7.9);
	c.insert(10.2);
	c.insert(34.476);

	EXPECT_NEAR(740.869, c.sum_of_squared_differences(), 0.001);
}