#include "pch.h"
#include "Calculator.h"
#include "InsufficientData.h"
#include "UndefinedResult.h"

#include <sstream>
#include <cmath>
#include <set>

// Reference dataset used in many tests: {2, 4, 4, 4, 5, 5, 7, 9}
//   mean 5, sum 40, SSD 32, population variance 4 (SD 2), sample variance 32/7
//   median 4.5, mode 4, Q1 4, Q3 6, IQR 2, MAD 1.5, RMS sqrt(29)

// ======================= Config =======================

TEST(CalculatorTests, ConfigDefaultIsPopulation)
{
	Calculator c;
	EXPECT_EQ(Config::Population, c.getConfig());
}

TEST(CalculatorTests, ConfigSetConfigToSampleAndBack)
{
	Calculator c;
	c.setConfig(Config::Sample);
	EXPECT_EQ(Config::Sample, c.getConfig());
	c.setConfig(Config::Population);
	EXPECT_EQ(Config::Population, c.getConfig());
}

TEST(CalculatorTests, ConfigPrintsPopulation)
{
	std::stringstream out;
	out << Config::Population;
	EXPECT_EQ(out.str(), "Population\n");
}

TEST(CalculatorTests, ConfigPrintsSample)
{
	std::stringstream out;
	out << Config::Sample;
	EXPECT_EQ(out.str(), "Sample\n");
}

TEST(CalculatorTests, ConfigPrintingCanBeChained)
{
	std::stringstream out;
	out << Config::Population << Config::Sample;
	EXPECT_EQ(out.str(), "Population\nSample\n");
}

// ======================= insert / insertRandom / size =======================

TEST(CalculatorTests, InsertSizeStartsAtZero)
{
	Calculator c;
	EXPECT_EQ(c.size(), 0);
}

TEST(CalculatorTests, InsertSizeGrowsWithEachInsert)
{
	Calculator c;
	c.insert(1.0);
	EXPECT_EQ(c.size(), 1);
	c.insert(2.0);
	EXPECT_EQ(c.size(), 2);
}

TEST(CalculatorTests, InsertDuplicatesAreKept)
{
	Calculator c;
	c.insert(3.0);
	c.insert(3.0);
	c.insert(3.0);
	EXPECT_EQ(c.size(), 3);
}

TEST(CalculatorTests, InsertInsertedOutOfOrderStaysSorted)
{
	Calculator c;
	c.insert(9.0);
	c.insert(1.0);
	c.insert(5.0);
	EXPECT_DOUBLE_EQ(c.min(), 1.0);
	EXPECT_DOUBLE_EQ(c.max(), 9.0);
	EXPECT_DOUBLE_EQ(c.median(), 5.0);
}

TEST(CalculatorTests, InsertRandomAddsRequestedNumberOfValues)
{
	Calculator c;
	c.insert(1.0);
	c.insertRandom(10, 5, 10);
	EXPECT_EQ(c.size(), 11);
}

TEST(CalculatorTests, InsertRandomReturnedDatasetHoldsOnlyTheNewValues)
{
	Calculator c;
	Dataset added = c.insertRandom(20, 5, 10);
	EXPECT_EQ(added.length(), 20);
	for (double v : added)
	{
		EXPECT_GE(v, 5.0);
		EXPECT_LE(v, 10.0);
	}
}

TEST(CalculatorTests, InsertRandomValuesStayWithinBoundsInCalculator)
{
	Calculator c;
	c.insertRandom(50, -3.5, 3.5);
	EXPECT_GE(c.min(), -3.5);
	EXPECT_LE(c.max(), 3.5);
}

TEST(CalculatorTests, InsertRandomCanBeCalledTwice)
{
	Calculator c;
	c.insertRandom(5, 0, 1);
	c.insertRandom(7, 0, 1);
	EXPECT_EQ(c.size(), 12);
}

// ======================= min / max / range =======================

TEST(CalculatorTests, MinMaxRangeMinAndMax)
{
	Calculator c;
	c.insert(5.1);
	c.insert(5.6);
	c.insert(-2.0);
	EXPECT_DOUBLE_EQ(c.min(), -2.0);
	EXPECT_DOUBLE_EQ(c.max(), 5.6);
}

TEST(CalculatorTests, MinMaxRangeMinAndMaxThrowOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.min(), InsufficientData);
	EXPECT_THROW(c.max(), InsufficientData);
}

TEST(CalculatorTests, MinMaxRangeSingleElementMinEqualsMax)
{
	Calculator c;
	c.insert(6.4);
	EXPECT_DOUBLE_EQ(c.min(), 6.4);
	EXPECT_DOUBLE_EQ(c.max(), 6.4);
}

TEST(CalculatorTests, MinMaxRangeMinAndMaxUpdateOnInsert)
{
	Calculator c;
	c.insert(5.0);
	c.insert(0.0);
	EXPECT_DOUBLE_EQ(c.min(), 0.0);
	c.insert(-10.5);
	EXPECT_DOUBLE_EQ(c.min(), -10.5);
	c.insert(20.0);
	EXPECT_DOUBLE_EQ(c.max(), 20.0);
}

TEST(CalculatorTests, MinMaxRangeRangeComputed)
{
	Calculator c;
	c.insert(1.0);
	c.insert(4.2);
	EXPECT_DOUBLE_EQ(c.range(), 3.2);
}

TEST(CalculatorTests, MinMaxRangeRangeUpdatesOnNewMin)
{
	Calculator c;
	c.insert(1.0);
	c.insert(4.2);
	c.insert(-1.0);
	EXPECT_DOUBLE_EQ(c.range(), 5.2);
}

TEST(CalculatorTests, MinMaxRangeRangeIsZeroForOneElement)
{
	Calculator c;
	c.insert(1.0);
	EXPECT_DOUBLE_EQ(c.range(), 0.0);
}

TEST(CalculatorTests, MinMaxRangeRangeThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.range(), InsufficientData);
}

// ======================= sum / mean =======================

TEST(CalculatorTests, SumSumsAllElements)
{
	Calculator c;
	c.insert(1.1);
	c.insert(2.2);
	c.insert(3.3);
	EXPECT_DOUBLE_EQ(c.sum(), 6.6);
}

TEST(CalculatorTests, SumEmptyIsZero)
{
	Calculator c;
	EXPECT_DOUBLE_EQ(c.sum(), 0.0);
}

TEST(CalculatorTests, SumNegativeNumbersCancel)
{
	Calculator c;
	c.insert(10.0);
	c.insert(-5.0);
	c.insert(-4.5);
	c.insert(-0.5);
	EXPECT_DOUBLE_EQ(c.sum(), 0.0);
}

TEST(CalculatorTests, SumDecimalsAreNotTruncated)
{
	Calculator c;
	c.insert(1.5);
	c.insert(2.5);
	EXPECT_DOUBLE_EQ(c.sum(), 4.0);
}

TEST(CalculatorTests, MeanKnownDataset)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.mean(), 5.0);
}

TEST(CalculatorTests, MeanSingleValue)
{
	Calculator c;
	c.insert(4.667);
	EXPECT_DOUBLE_EQ(c.mean(), 4.667);
}

TEST(CalculatorTests, MeanResultIsFractional)
{
	Calculator c;
	c.insert(1.0);
	c.insert(2.0);
	EXPECT_DOUBLE_EQ(c.mean(), 1.5);
}

TEST(CalculatorTests, MeanNegativeValues)
{
	Calculator c;
	c.insert(10.0);
	c.insert(-5.0);
	c.insert(-4.5);
	c.insert(-0.5);
	EXPECT_DOUBLE_EQ(c.mean(), 0.0);
}

TEST(CalculatorTests, MeanThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.mean(), InsufficientData);
}

TEST(CalculatorTests, MeanSameInBothConfigs)
{
	Calculator c;
	c.insert(1.0);
	c.insert(2.0);
	c.insert(6.0);
	double population = c.mean();
	c.setConfig(Config::Sample);
	EXPECT_DOUBLE_EQ(c.mean(), population);
}

// ======================= median =======================

TEST(CalculatorTests, MedianThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.median(), InsufficientData);
}

TEST(CalculatorTests, MedianSingleElement)
{
	Calculator c;
	c.insert(7.0);
	EXPECT_DOUBLE_EQ(c.median(), 7.0);
}

TEST(CalculatorTests, MedianTwoElementsAveraged)
{
	Calculator c;
	c.insert(1.0);
	c.insert(2.0);
	EXPECT_DOUBLE_EQ(c.median(), 1.5);
}

TEST(CalculatorTests, MedianOddCount)
{
	Calculator c;
	c.insert(1.2);
	c.insert(5.4);
	c.insert(3.9);
	EXPECT_DOUBLE_EQ(c.median(), 3.9);
}

TEST(CalculatorTests, MedianOddCountNegatives)
{
	Calculator c;
	c.insert(-10.5);
	c.insert(-1.5);
	c.insert(-7.5);
	EXPECT_DOUBLE_EQ(c.median(), -7.5);
}

TEST(CalculatorTests, MedianEvenCount)
{
	Calculator c;
	c.insert(1.2);
	c.insert(5.4);
	c.insert(3.9);
	c.insert(6.0);
	EXPECT_NEAR(c.median(), 4.65, 1e-9);
}

TEST(CalculatorTests, MedianEvenCountNegatives)
{
	Calculator c;
	c.insert(-10.5);
	c.insert(-1.5);
	c.insert(-7.5);
	c.insert(-11.5);
	EXPECT_NEAR(c.median(), -9.0, 1e-9);
}

TEST(CalculatorTests, MedianEvenCountMixedSigns)
{
	Calculator c;
	c.insert(-5.6);
	c.insert(4.2);
	c.insert(-2.5);
	c.insert(1.2);
	EXPECT_NEAR(c.median(), -0.65, 1e-9);
}

TEST(CalculatorTests, MedianReferenceDataset)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.median(), 4.5);
}

// ======================= modes =======================

TEST(CalculatorTests, ModeEmptyDatasetHasNoModes)
{
	Calculator c;
	EXPECT_TRUE(c.modes().isEmpty());
}

TEST(CalculatorTests, ModeSingleValue)
{
	Calculator c;
	c.insert(1.1);
	Dataset m = c.modes();
	ASSERT_EQ(m.length(), 1);
	EXPECT_DOUBLE_EQ(m[0], 1.1);
}

TEST(CalculatorTests, ModeModeAtBeginning)
{
	Calculator c;
	for (double v : { 1.2, 1.2, 3.2, 5.2 })
		c.insert(v);
	Dataset m = c.modes();
	ASSERT_EQ(m.length(), 1);
	EXPECT_DOUBLE_EQ(m[0], 1.2);
}

TEST(CalculatorTests, ModeModeInMiddle)
{
	Calculator c;
	for (double v : { 1.2, 3.2, 3.2, 5.2 })
		c.insert(v);
	Dataset m = c.modes();
	ASSERT_EQ(m.length(), 1);
	EXPECT_DOUBLE_EQ(m[0], 3.2);
}

TEST(CalculatorTests, ModeModeAtEnd)
{
	Calculator c;
	for (double v : { 1.2, 3.2, 5.2, 5.2 })
		c.insert(v);
	Dataset m = c.modes();
	ASSERT_EQ(m.length(), 1);
	EXPECT_DOUBLE_EQ(m[0], 5.2);
}

TEST(CalculatorTests, ModeTieBetweenTwo)
{
	Calculator c;
	for (double v : { 1.2, 1.2, 3.2, 3.2, 5.2 })
		c.insert(v);
	Dataset m = c.modes();
	ASSERT_EQ(m.length(), 2);
	EXPECT_DOUBLE_EQ(m[0], 1.2);
	EXPECT_DOUBLE_EQ(m[1], 3.2);
}

TEST(CalculatorTests, ModeTieBetweenThree)
{
	Calculator c;
	for (double v : { 1.2, 1.2, 3.2, 3.2, 5.2, 5.2 })
		c.insert(v);
	Dataset m = c.modes();
	ASSERT_EQ(m.length(), 3);
	EXPECT_DOUBLE_EQ(m[0], 1.2);
	EXPECT_DOUBLE_EQ(m[1], 3.2);
	EXPECT_DOUBLE_EQ(m[2], 5.2);
}

TEST(CalculatorTests, ModeAllIdenticalValues)
{
	Calculator c;
	for (int i = 0; i < 4; ++i)
		c.insert(3.0);
	Dataset m = c.modes();
	ASSERT_EQ(m.length(), 1);
	EXPECT_DOUBLE_EQ(m[0], 3.0);
}

TEST(CalculatorTests, ModeAllUniqueReturnsEveryValue)
{
	// documents current behavior: every value has frequency 1, so all are modes
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0 })
		c.insert(v);
	EXPECT_EQ(c.modes().length(), 3);
}

TEST(CalculatorTests, ModeInsertionOrderDoesNotMatter)
{
	Calculator c;
	for (double v : { 9.0, 4.0, 5.0, 4.0, 7.0, 4.0, 2.0, 5.0 })
		c.insert(v);
	Dataset m = c.modes();
	ASSERT_EQ(m.length(), 1);
	EXPECT_DOUBLE_EQ(m[0], 4.0);
}

// ======================= variance =======================

TEST(CalculatorTests, VariancePopulationThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.variance(), InsufficientData);
}

TEST(CalculatorTests, VariancePopulationOneValueIsZero)
{
	Calculator c;
	c.insert(1.2);
	EXPECT_DOUBLE_EQ(c.variance(), 0.0);
}

TEST(CalculatorTests, VariancePopulationKnownDataset)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.variance(), 4.0);
}

TEST(CalculatorTests, VariancePopulationDecimals)
{
	Calculator c;
	for (double v : { 1.2, 5.4, 10.7, 13.6 })
		c.insert(v);
	EXPECT_NEAR(c.variance(), 22.8368, 1e-4);
}

TEST(CalculatorTests, VarianceSampleThrowsOnEmpty)
{
	Calculator c;
	c.setConfig(Config::Sample);
	EXPECT_THROW(c.variance(), InsufficientData);
}

TEST(CalculatorTests, VarianceSampleThrowsOnOneValue)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(1.2);
	EXPECT_THROW(c.variance(), InsufficientData);
}

TEST(CalculatorTests, VarianceSampleTwoValues)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(1.2);
	c.insert(2.2);
	EXPECT_NEAR(c.variance(), 0.5, 1e-9);
}

TEST(CalculatorTests, VarianceSampleKnownDataset)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.variance(), 32.0 / 7.0, 1e-12);
}

TEST(CalculatorTests, VarianceSampleDecimals)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 1.2, 3.6, 7.4, 10.5, 18.3 })
		c.insert(v);
	EXPECT_NEAR(c.variance(), 44.525, 1e-3);
}

TEST(CalculatorTests, VarianceSampleIsLargerThanPopulation)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0 })
		c.insert(v);
	double population = c.variance();
	c.setConfig(Config::Sample);
	EXPECT_GT(c.variance(), population);
}

TEST(CalculatorTests, VarianceIdenticalValuesGiveZero)
{
	Calculator c;
	for (int i = 0; i < 5; ++i)
		c.insert(3.0);
	EXPECT_DOUBLE_EQ(c.variance(), 0.0);
}

// ======================= standard deviation =======================

TEST(CalculatorTests, StandardDeviationPopulationThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.standard_deviation(), InsufficientData);
}

TEST(CalculatorTests, StandardDeviationPopulationOneValueIsZero)
{
	Calculator c;
	c.insert(1.2);
	EXPECT_DOUBLE_EQ(c.standard_deviation(), 0.0);
}

TEST(CalculatorTests, StandardDeviationPopulationKnownDataset)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.standard_deviation(), 2.0);
}

TEST(CalculatorTests, StandardDeviationPopulationDecimals)
{
	Calculator c;
	for (double v : { 1.2, 5.4, 10.7, 13.6 })
		c.insert(v);
	EXPECT_NEAR(c.standard_deviation(), 4.7787, 1e-4);
}

TEST(CalculatorTests, StandardDeviationSampleThrowsOnEmptyAndOne)
{
	Calculator c;
	c.setConfig(Config::Sample);
	EXPECT_THROW(c.standard_deviation(), InsufficientData);
	c.insert(1.2);
	EXPECT_THROW(c.standard_deviation(), InsufficientData);
}

TEST(CalculatorTests, StandardDeviationSampleTwoValues)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(1.2);
	c.insert(2.2);
	EXPECT_NEAR(c.standard_deviation(), 0.7071, 1e-4);
}

TEST(CalculatorTests, StandardDeviationSampleDecimals)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 1.2, 3.6, 7.4, 10.5, 18.3 })
		c.insert(v);
	EXPECT_NEAR(c.standard_deviation(), 6.6727, 1e-4);
}

TEST(CalculatorTests, StandardDeviationIsSquareRootOfVariance)
{
	Calculator c;
	for (double v : { 1.0, 5.0, 9.0, 20.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.standard_deviation(), std::sqrt(c.variance()));
}

// ======================= midrange =======================

TEST(CalculatorTests, MidrangeThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.midrange(), InsufficientData);
}

TEST(CalculatorTests, MidrangeSingleValue)
{
	Calculator c;
	c.insert(1.2);
	EXPECT_DOUBLE_EQ(c.midrange(), 1.2);
}

TEST(CalculatorTests, MidrangeComputed)
{
	Calculator c;
	for (double v : { 1.2, 3.6, 7.4, 10.5, 18.3 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.midrange(), 9.75);
}

TEST(CalculatorTests, MidrangeSameInBothConfigs)
{
	Calculator c;
	for (double v : { 1.2, 3.6, 7.4, 10.5, 18.3 })
		c.insert(v);
	c.setConfig(Config::Sample);
	EXPECT_DOUBLE_EQ(c.midrange(), 9.75);
}

TEST(CalculatorTests, MidrangeNegativeValues)
{
	Calculator c;
	c.insert(-10.0);
	c.insert(-2.0);
	EXPECT_DOUBLE_EQ(c.midrange(), -6.0);
}

// ======================= quartiles / IQR =======================

TEST(CalculatorTests, QuartileThrowsBelowThreeElements)
{
	Calculator c;
	EXPECT_THROW(c.quartiles(), InsufficientData);
	c.insert(1.2);
	EXPECT_THROW(c.quartiles(), InsufficientData);
	c.insert(5.2);
	EXPECT_THROW(c.quartiles(), InsufficientData);
}

TEST(CalculatorTests, QuartileThreeElements)
{
	Calculator c;
	c.insert(1.0);
	c.insert(2.0);
	c.insert(3.0);
	Dataset q = c.quartiles();
	ASSERT_EQ(q.length(), 2);
	EXPECT_DOUBLE_EQ(q[0], 1.0);
	EXPECT_DOUBLE_EQ(q[1], 3.0);
}

TEST(CalculatorTests, QuartileFiveElements)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0, 5.0 })
		c.insert(v);
	Dataset q = c.quartiles();
	EXPECT_DOUBLE_EQ(q[0], 1.5);
	EXPECT_DOUBLE_EQ(q[1], 4.5);
}

TEST(CalculatorTests, QuartileSevenElements)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0 })
		c.insert(v);
	Dataset q = c.quartiles();
	EXPECT_DOUBLE_EQ(q[0], 2.0);
	EXPECT_DOUBLE_EQ(q[1], 6.0);
}

TEST(CalculatorTests, QuartileOddCountMixedSigns)
{
	Calculator c;
	for (double v : { -6.5, -4.3, -1.3, 6.9, 19.5 })
		c.insert(v);
	Dataset q = c.quartiles();
	EXPECT_NEAR(q[0], -5.4, 1e-9);
	EXPECT_NEAR(q[1], 13.2, 1e-9);
}

TEST(CalculatorTests, QuartileFourElements)
{
	Calculator c;
	for (double v : { 1.2, 5.2, 6.4, 10.5 })
		c.insert(v);
	Dataset q = c.quartiles();
	EXPECT_NEAR(q[0], 3.2, 1e-9);
	EXPECT_NEAR(q[1], 8.45, 1e-9);
}

TEST(CalculatorTests, QuartileSixElements)
{
	Calculator c;
	for (double v : { 1.2, 5.2, 6.4, 10.5, 13.6, 29.5 })
		c.insert(v);
	Dataset q = c.quartiles();
	EXPECT_NEAR(q[0], 5.2, 1e-9);
	EXPECT_NEAR(q[1], 13.6, 1e-9);
}

TEST(CalculatorTests, QuartileEightElements)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	Dataset q = c.quartiles();
	EXPECT_DOUBLE_EQ(q[0], 4.0);
	EXPECT_DOUBLE_EQ(q[1], 6.0);
}

TEST(CalculatorTests, QuartileTenElementsMixedSigns)
{
	Calculator c;
	for (double v : { -30.1, -27.5, -15.4, -5.4, 1.2, 5.2, 6.4, 10.5, 13.6, 29.5 })
		c.insert(v);
	Dataset q = c.quartiles();
	EXPECT_NEAR(q[0], -15.4, 1e-9);
	EXPECT_NEAR(q[1], 10.5, 1e-9);
}

TEST(CalculatorTests, QuartileQ1IsNotAboveMedianAndQ3IsNotBelow)
{
	Calculator c;
	for (double v : { 3.0, 9.0, 1.0, 7.0, 5.0, 11.0, 2.0 })
		c.insert(v);
	Dataset q = c.quartiles();
	EXPECT_LE(q[0], c.median());
	EXPECT_GE(q[1], c.median());
}

TEST(CalculatorTests, IqrThrowsBelowThreeElements)
{
	Calculator c;
	EXPECT_THROW(c.interquartile_range(), InsufficientData);
	c.insert(1.0);
	c.insert(2.0);
	EXPECT_THROW(c.interquartile_range(), InsufficientData);
}

TEST(CalculatorTests, IqrThreeElements)
{
	Calculator c;
	c.insert(1.0);
	c.insert(2.0);
	c.insert(3.0);
	EXPECT_DOUBLE_EQ(c.interquartile_range(), 2.0);
}

TEST(CalculatorTests, IqrEightElements)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.interquartile_range(), 2.0);
}

TEST(CalculatorTests, IqrIdenticalValuesGiveZero)
{
	Calculator c;
	for (int i = 0; i < 5; ++i)
		c.insert(4.0);
	EXPECT_DOUBLE_EQ(c.interquartile_range(), 0.0);
}

// ======================= outliers =======================

TEST(CalculatorTests, OutlierThrowsBelowThreeElements)
{
	Calculator c;
	EXPECT_THROW(c.outliers(), InsufficientData);
	c.insert(1.2);
	EXPECT_THROW(c.outliers(), InsufficientData);
	c.insert(3.2);
	EXPECT_THROW(c.outliers(), InsufficientData);
}

TEST(CalculatorTests, OutlierNoOutliers)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0, 5.0 })
		c.insert(v);
	EXPECT_TRUE(c.outliers().empty());
}

TEST(CalculatorTests, OutlierValueExactlyOnUpperFenceIsNotAnOutlier)
{
	// Q1 = 4, Q3 = 6, IQR = 2, upper fence = 9
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_TRUE(c.outliers().empty());
}

TEST(CalculatorTests, OutlierFoundBelowLowerFence)
{
	Calculator c;
	for (double v : { -50.0, -10.4, -5.4, -3.1, 0.1, 3.2, 7.9, 10.2 })
		c.insert(v);
	std::set<double> o = c.outliers();
	ASSERT_EQ(o.size(), 1u);
	EXPECT_DOUBLE_EQ(*o.begin(), -50.0);
}

TEST(CalculatorTests, OutlierFoundAboveUpperFence)
{
	Calculator c;
	for (double v : { -10.4, -5.4, -3.1, 0.1, 3.2, 7.9, 10.2, 50.0 })
		c.insert(v);
	std::set<double> o = c.outliers();
	ASSERT_EQ(o.size(), 1u);
	EXPECT_DOUBLE_EQ(*o.begin(), 50.0);
}

TEST(CalculatorTests, OutlierFoundAboveAndBelow)
{
	// lower fence = -33.325, upper fence = 34.475
	Calculator c;
	for (double v : { -33.326, -10.4, -5.4, -3.1, 0.1, 3.2, 7.9, 10.2, 34.476 })
		c.insert(v);
	std::set<double> o = c.outliers();
	ASSERT_EQ(o.size(), 2u);
	EXPECT_EQ(o.count(-33.326), 1u);
	EXPECT_EQ(o.count(34.476), 1u);
}

TEST(CalculatorTests, OutlierOddCountWithLargeOutlier)
{
	// Q1 = 2, Q3 = 6, IQR = 4, fences -4 and 12
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 100.0 })
		c.insert(v);
	std::set<double> o = c.outliers();
	ASSERT_EQ(o.size(), 1u);
	EXPECT_EQ(o.count(100.0), 1u);
}

TEST(CalculatorTests, OutlierDuplicateOutliersAppearOnce)
{
	// 10 values: Q1 = 3, Q3 = 8, IQR = 5, upper fence = 15.5
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 100.0, 100.0 })
		c.insert(v);
	EXPECT_EQ(c.outliers().count(100.0), 1u);
	EXPECT_EQ(c.outliers().size(), 1u);
}

// ======================= sum of squared differences =======================

TEST(CalculatorTests, SumOfSquaresThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.sum_of_squared_differences(), InsufficientData);
}

TEST(CalculatorTests, SumOfSquaresOneElementIsZero)
{
	Calculator c;
	c.insert(1.2);
	EXPECT_DOUBLE_EQ(c.sum_of_squared_differences(), 0.0);
}

TEST(CalculatorTests, SumOfSquaresKnownDataset)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.sum_of_squared_differences(), 32.0);
}

TEST(CalculatorTests, SumOfSquaresNegativeValues)
{
	Calculator c;
	c.insert(-1.4);
	c.insert(-1.6);
	EXPECT_NEAR(c.sum_of_squared_differences(), 0.02, 1e-9);
}

TEST(CalculatorTests, SumOfSquaresPositiveValues)
{
	Calculator c;
	for (double v : { 0.1, 3.2, 7.9, 10.2, 34.476 })
		c.insert(v);
	EXPECT_NEAR(c.sum_of_squared_differences(), 740.869, 1e-3);
}

TEST(CalculatorTests, SumOfSquaresSameInBothConfigs)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 6.0 })
		c.insert(v);
	double population = c.sum_of_squared_differences();
	c.setConfig(Config::Sample);
	EXPECT_DOUBLE_EQ(c.sum_of_squared_differences(), population);
}

// ======================= mean absolute deviation =======================

TEST(CalculatorTests, MeanAbsoluteDeviationThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.mean_absolute_deviation(), InsufficientData);
}

TEST(CalculatorTests, MeanAbsoluteDeviationSingleValueIsZero)
{
	Calculator c;
	c.insert(7.0);
	EXPECT_DOUBLE_EQ(c.mean_absolute_deviation(), 0.0);
}

TEST(CalculatorTests, MeanAbsoluteDeviationKnownDataset)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.mean_absolute_deviation(), 1.5);
}

TEST(CalculatorTests, MeanAbsoluteDeviationOddCount)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0, 5.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.mean_absolute_deviation(), 1.2);
}

TEST(CalculatorTests, MeanAbsoluteDeviationEvenCount)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.mean_absolute_deviation(), 1.0);
}

TEST(CalculatorTests, MeanAbsoluteDeviationNegativeValuesUseAbsoluteDifference)
{
	Calculator c;
	c.insert(-3.0);
	c.insert(3.0);
	EXPECT_DOUBLE_EQ(c.mean_absolute_deviation(), 3.0);
}

TEST(CalculatorTests, MeanAbsoluteDeviationAllIdenticalValuesIsZero)
{
	Calculator c;
	for (int i = 0; i < 4; ++i)
		c.insert(3.0);
	EXPECT_DOUBLE_EQ(c.mean_absolute_deviation(), 0.0);
}

TEST(CalculatorTests, MeanAbsoluteDeviationSameInBothConfigs)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	double population = c.mean_absolute_deviation();
	c.setConfig(Config::Sample);
	EXPECT_DOUBLE_EQ(c.mean_absolute_deviation(), population);
}

// ======================= root mean square =======================

TEST(CalculatorTests, RootMeanSquareThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.root_mean_square(), InsufficientData);
}

TEST(CalculatorTests, RootMeanSquareSingleValueIsItsAbsoluteValue)
{
	Calculator c;
	c.insert(-4.0);
	EXPECT_DOUBLE_EQ(c.root_mean_square(), 4.0);
}

TEST(CalculatorTests, RootMeanSquareKnownDataset)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.root_mean_square(), std::sqrt(29.0), 1e-12);
}

TEST(CalculatorTests, RootMeanSquareSignsDoNotCancel)
{
	Calculator c;
	c.insert(-3.0);
	c.insert(3.0);
	EXPECT_DOUBLE_EQ(c.root_mean_square(), 3.0);
}

TEST(CalculatorTests, RootMeanSquareThreeFourFive)
{
	Calculator c;
	c.insert(3.0);
	c.insert(4.0);
	EXPECT_NEAR(c.root_mean_square(), std::sqrt(12.5), 1e-12);
}

// ======================= standard error of the mean =======================

TEST(CalculatorTests, StandardErrorMeanThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.standard_error_mean(), InsufficientData);
}

TEST(CalculatorTests, StandardErrorMeanSampleThrowsOnOneValue)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(1.0);
	EXPECT_THROW(c.standard_error_mean(), InsufficientData);
}

TEST(CalculatorTests, StandardErrorMeanPopulationOneValueIsZero)
{
	Calculator c;
	c.insert(1.0);
	EXPECT_DOUBLE_EQ(c.standard_error_mean(), 0.0);
}

TEST(CalculatorTests, StandardErrorMeanPopulationKnownDataset)
{
	// SD = 2, n = 8 -> 2 / sqrt(8)
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.standard_error_mean(), 2.0 / std::sqrt(8.0), 1e-12);
}

TEST(CalculatorTests, StandardErrorMeanSampleKnownDataset)
{
	// sample SD = sqrt(32/7), n = 8 -> sqrt(4/7)
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.standard_error_mean(), std::sqrt(4.0 / 7.0), 1e-12);
}

// ======================= skewness =======================

TEST(CalculatorTests, SkewnessThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.skewness(), InsufficientData);
}

TEST(CalculatorTests, SkewnessSampleThrowsBelowThreeValues)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(1.0);
	EXPECT_THROW(c.skewness(), InsufficientData);
	c.insert(2.0);
	EXPECT_THROW(c.skewness(), InsufficientData);
}

TEST(CalculatorTests, SkewnessPopulationOneValueThrowsUndefined)
{
	Calculator c;
	c.insert(5.0);
	EXPECT_THROW(c.skewness(), UndefinedResult);
}

TEST(CalculatorTests, SkewnessPopulationIdenticalValuesThrowsUndefined)
{
	Calculator c;
	for (int i = 0; i < 4; ++i)
		c.insert(3.0);
	EXPECT_THROW(c.skewness(), UndefinedResult);
}

TEST(CalculatorTests, SkewnessSampleIdenticalValuesThrowsUndefined)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (int i = 0; i < 4; ++i)
		c.insert(3.0);
	EXPECT_THROW(c.skewness(), UndefinedResult);
}

TEST(CalculatorTests, SkewnessSymmetricDataIsZeroPopulation)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0, 5.0 })
		c.insert(v);
	EXPECT_NEAR(c.skewness(), 0.0, 1e-12);
}

TEST(CalculatorTests, SkewnessSymmetricDataIsZeroSample)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 1.0, 2.0, 3.0, 4.0, 5.0 })
		c.insert(v);
	EXPECT_NEAR(c.skewness(), 0.0, 1e-12);
}

TEST(CalculatorTests, SkewnessPopulationRightSkewed)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0, 10.0 })
		c.insert(v);
	EXPECT_NEAR(c.skewness(), 1.1384, 1e-3);
}

TEST(CalculatorTests, SkewnessSampleRightSkewed)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 1.0, 2.0, 3.0, 4.0, 10.0 })
		c.insert(v);
	EXPECT_NEAR(c.skewness(), 1.6971, 1e-3);
}

TEST(CalculatorTests, SkewnessPopulationLeftSkewedIsNegative)
{
	Calculator c;
	for (double v : { -10.0, -4.0, -3.0, -2.0, -1.0 })
		c.insert(v);
	EXPECT_LT(c.skewness(), 0.0);
	EXPECT_NEAR(c.skewness(), -1.1384, 1e-3);
}

TEST(CalculatorTests, SkewnessSampleLeftSkewedIsNegative)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { -10.0, -4.0, -3.0, -2.0, -1.0 })
		c.insert(v);
	EXPECT_NEAR(c.skewness(), -1.6971, 1e-3);
}

TEST(CalculatorTests, SkewnessPopulationReferenceDataset)
{
	// sum of cubed deviations = 42, SD = 2 -> 42 / (8 * 8)
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.skewness(), 0.65625, 1e-9);
}

TEST(CalculatorTests, SkewnessSampleReferenceDataset)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.skewness(), 0.8185, 1e-3);
}

TEST(CalculatorTests, SkewnessSampleAllowsExactlyThreeValues)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(1.0);
	c.insert(2.0);
	c.insert(6.0);
	EXPECT_NO_THROW(c.skewness());
	EXPECT_GT(c.skewness(), 0.0);
}

TEST(CalculatorTests, SkewnessSampleDiffersFromPopulation)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0, 10.0 })
		c.insert(v);
	double population = c.skewness();
	c.setConfig(Config::Sample);
	EXPECT_NE(c.skewness(), population);
}

// ======================= kurtosis =======================
// Reference dataset {2, 4, 4, 4, 5, 5, 7, 9}: sum of 4th-power deviations = 356
//   population kurtosis = 356 / (8 * 16) = 2.78125
//   sample kurtosis     = 5.840625

TEST(CalculatorTests, KurtosisThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.kurtosis(), InsufficientData);
}

TEST(CalculatorTests, KurtosisSampleThrowsBelowFourValues)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 1.0, 2.0, 3.0 })
		c.insert(v);
	EXPECT_THROW(c.kurtosis(), InsufficientData);
}

TEST(CalculatorTests, KurtosisSampleAllowsExactlyFourValues)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 1.0, 2.0, 3.0, 10.0 })
		c.insert(v);
	EXPECT_NO_THROW(c.kurtosis());
}

TEST(CalculatorTests, KurtosisPopulationOneValueIsUndefined)
{
	Calculator c;
	c.insert(5.0);
	EXPECT_THROW(c.kurtosis(), UndefinedResult);
}

TEST(CalculatorTests, KurtosisIdenticalValuesIsUndefined)
{
	Calculator c;
	for (int i = 0; i < 5; ++i)
		c.insert(3.0);
	EXPECT_THROW(c.kurtosis(), UndefinedResult);
}

TEST(CalculatorTests, KurtosisPopulationReferenceDataset)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.kurtosis(), 2.78125, 1e-9);
}

TEST(CalculatorTests, KurtosisSampleReferenceDataset)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.kurtosis(), 5.840625, 1e-6);
}

TEST(CalculatorTests, KurtosisPopulationTwoPointDistributionIsOne)
{
	Calculator c;
	for (double v : { -1.0, 1.0, -1.0, 1.0 })
		c.insert(v);
	EXPECT_NEAR(c.kurtosis(), 1.0, 1e-12);
}

// ======================= kurtosis excess =======================
// population excess = 2.78125 - 3 = -0.21875, sample excess = 0.940625

TEST(CalculatorTests, KurtosisExcessThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.kurtosis_excess(), InsufficientData);
}

TEST(CalculatorTests, KurtosisExcessSampleThrowsBelowFourValues)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 1.0, 2.0, 3.0 })
		c.insert(v);
	EXPECT_THROW(c.kurtosis_excess(), InsufficientData);
}

TEST(CalculatorTests, KurtosisExcessIdenticalValuesIsUndefined)
{
	Calculator c;
	for (int i = 0; i < 5; ++i)
		c.insert(3.0);
	EXPECT_THROW(c.kurtosis_excess(), UndefinedResult);
}

TEST(CalculatorTests, KurtosisExcessPopulationReferenceDataset)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.kurtosis_excess(), -0.21875, 1e-9);
}

TEST(CalculatorTests, KurtosisExcessSampleReferenceDataset)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.kurtosis_excess(), 0.940625, 1e-6);
}

TEST(CalculatorTests, KurtosisExcessPopulationIsKurtosisMinusThree)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0, 4.0, 10.0, 12.5 })
		c.insert(v);
	EXPECT_NEAR(c.kurtosis_excess(), c.kurtosis() - 3.0, 1e-12);
}

TEST(CalculatorTests, KurtosisExcessPopulationTwoPointDistributionIsMinusTwo)
{
	Calculator c;
	for (double v : { -1.0, 1.0, -1.0, 1.0 })
		c.insert(v);
	EXPECT_NEAR(c.kurtosis_excess(), -2.0, 1e-12);
}

// ======================= coefficient of variation =======================

TEST(CalculatorTests, CoefficientOfVariationThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.coefficient_of_variation(), InsufficientData);
}

TEST(CalculatorTests, CoefficientOfVariationSampleThrowsOnOneValue)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(5.0);
	EXPECT_THROW(c.coefficient_of_variation(), InsufficientData);
}

TEST(CalculatorTests, CoefficientOfVariationPopulationOneValueIsZero)
{
	Calculator c;
	c.insert(5.0);
	EXPECT_DOUBLE_EQ(c.coefficient_of_variation(), 0.0);
}

TEST(CalculatorTests, CoefficientOfVariationMeanZeroIsUndefined)
{
	Calculator c;
	c.insert(-1.0);
	c.insert(1.0);
	EXPECT_THROW(c.coefficient_of_variation(), UndefinedResult);
}

TEST(CalculatorTests, CoefficientOfVariationPopulationReferenceDataset)
{
	// SD 2 / mean 5
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.coefficient_of_variation(), 0.4);
}

TEST(CalculatorTests, CoefficientOfVariationSampleReferenceDataset)
{
	// sqrt(32/7) / 5
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.coefficient_of_variation(), 0.427618, 1e-6);
}

TEST(CalculatorTests, CoefficientOfVariationNegativeMeanIsNegative)
{
	// mean -4, population SD sqrt(8/3)
	Calculator c;
	for (double v : { -2.0, -4.0, -6.0 })
		c.insert(v);
	EXPECT_NEAR(c.coefficient_of_variation(), -0.408248, 1e-6);
}

// ======================= relative standard deviation =======================

TEST(CalculatorTests, RelativeStandardDeviationThrowsOnEmpty)
{
	Calculator c;
	EXPECT_THROW(c.relative_standard_deviation(), InsufficientData);
}

TEST(CalculatorTests, RelativeStandardDeviationSampleThrowsOnOneValue)
{
	Calculator c;
	c.setConfig(Config::Sample);
	c.insert(5.0);
	EXPECT_THROW(c.relative_standard_deviation(), InsufficientData);
}

TEST(CalculatorTests, RelativeStandardDeviationMeanZeroIsUndefined)
{
	Calculator c;
	c.insert(-1.0);
	c.insert(1.0);
	EXPECT_THROW(c.relative_standard_deviation(), UndefinedResult);
}

TEST(CalculatorTests, RelativeStandardDeviationPopulationReferenceDataset)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_DOUBLE_EQ(c.relative_standard_deviation(), 40.0);
}

TEST(CalculatorTests, RelativeStandardDeviationSampleReferenceDataset)
{
	Calculator c;
	c.setConfig(Config::Sample);
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_NEAR(c.relative_standard_deviation(), 42.7618, 1e-4);
}

TEST(CalculatorTests, RelativeStandardDeviationIsHundredTimesCoefficientOfVariation)
{
	Calculator c;
	for (double v : { 1.5, 2.5, 9.0, 11.0 })
		c.insert(v);
	EXPECT_NEAR(c.relative_standard_deviation(), 100.0 * c.coefficient_of_variation(), 1e-9);
}

TEST(CalculatorTests, RelativeStandardDeviationNegativeMeanIsNegative)
{
	Calculator c;
	for (double v : { -2.0, -4.0, -6.0 })
		c.insert(v);
	EXPECT_NEAR(c.relative_standard_deviation(), -40.8248, 1e-4);
}

// ======================= frequencies =======================

TEST(CalculatorTests, FrequenciesEmptyDatasetGivesEmptyMap)
{
	Calculator c;
	EXPECT_TRUE(c.frequencies().empty());
}

TEST(CalculatorTests, FrequenciesSingleValue)
{
	Calculator c;
	c.insert(4.5);
	std::map<double, int> f = c.frequencies();
	ASSERT_EQ(f.size(), 1u);
	EXPECT_EQ(f.at(4.5), 1);
}

TEST(CalculatorTests, FrequenciesAllUniqueValuesHaveCountOne)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 3.0 })
		c.insert(v);
	EXPECT_EQ(c.frequencies(), (std::map<double, int>{ { 1.0, 1 }, { 2.0, 1 }, { 3.0, 1 } }));
}

TEST(CalculatorTests, FrequenciesCountsDuplicates)
{
	Calculator c;
	for (double v : { 1.0, 1.0, 2.0, 3.0, 3.0, 3.0 })
		c.insert(v);
	EXPECT_EQ(c.frequencies(), (std::map<double, int>{ { 1.0, 2 }, { 2.0, 1 }, { 3.0, 3 } }));
}

TEST(CalculatorTests, FrequenciesAllIdenticalValues)
{
	Calculator c;
	for (int i = 0; i < 5; ++i)
		c.insert(7.0);
	std::map<double, int> f = c.frequencies();
	ASSERT_EQ(f.size(), 1u);
	EXPECT_EQ(f.at(7.0), 5);
}

TEST(CalculatorTests, FrequenciesReferenceDataset)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	EXPECT_EQ(c.frequencies(),
		(std::map<double, int>{ { 2.0, 1 }, { 4.0, 3 }, { 5.0, 2 }, { 7.0, 1 }, { 9.0, 1 } }));
}

TEST(CalculatorTests, FrequenciesNegativeAndZeroValues)
{
	Calculator c;
	for (double v : { -3.0, -3.0, 0.0, 0.0, 0.0, 2.0 })
		c.insert(v);
	EXPECT_EQ(c.frequencies(), (std::map<double, int>{ { -3.0, 2 }, { 0.0, 3 }, { 2.0, 1 } }));
}

TEST(CalculatorTests, FrequenciesDecimalValues)
{
	Calculator c;
	for (double v : { 1.25, 1.25, 1.5, 3.75, 3.75, 3.75 })
		c.insert(v);
	std::map<double, int> f = c.frequencies();
	ASSERT_EQ(f.size(), 3u);
	EXPECT_EQ(f.at(1.25), 2);
	EXPECT_EQ(f.at(1.5), 1);
	EXPECT_EQ(f.at(3.75), 3);
}

TEST(CalculatorTests, FrequenciesKeysAreInAscendingOrder)
{
	Calculator c;
	for (double v : { 9.0, 1.0, 5.0, 1.0, 7.0 })
		c.insert(v);
	std::vector<double> keys;
	for (const auto &entry : c.frequencies())
		keys.push_back(entry.first);
	EXPECT_EQ(keys, (std::vector<double>{ 1.0, 5.0, 7.0, 9.0 }));
}

TEST(CalculatorTests, FrequenciesInsertionOrderDoesNotMatter)
{
	Calculator a;
	for (double v : { 5.0, 1.0, 5.0, 3.0, 1.0, 5.0 })
		a.insert(v);

	Calculator b;
	for (double v : { 1.0, 1.0, 3.0, 5.0, 5.0, 5.0 })
		b.insert(v);

	EXPECT_EQ(a.frequencies(), b.frequencies());
}

TEST(CalculatorTests, FrequenciesSumToSize)
{
	Calculator c;
	for (double v : { 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 })
		c.insert(v);
	int total = 0;
	for (const auto &entry : c.frequencies())
		total += entry.second;
	EXPECT_EQ(total, c.size());
}

TEST(CalculatorTests, FrequenciesUpdateAfterMoreInserts)
{
	Calculator c;
	c.insert(1.0);
	c.insert(1.0);
	EXPECT_EQ(c.frequencies().at(1.0), 2);
	c.insert(1.0);
	c.insert(2.0);
	std::map<double, int> f = c.frequencies();
	EXPECT_EQ(f.at(1.0), 3);
	EXPECT_EQ(f.at(2.0), 1);
}

TEST(CalculatorTests, FrequenciesDoNotModifyTheDataset)
{
	Calculator c;
	for (double v : { 1.0, 1.0, 2.0 })
		c.insert(v);
	c.frequencies();
	EXPECT_EQ(c.size(), 3);
	EXPECT_DOUBLE_EQ(c.sum(), 4.0);
}

TEST(CalculatorTests, FrequenciesSameInBothConfigs)
{
	Calculator c;
	for (double v : { 1.0, 1.0, 2.0, 3.0 })
		c.insert(v);
	std::map<double, int> population = c.frequencies();
	c.setConfig(Config::Sample);
	EXPECT_EQ(c.frequencies(), population);
}

TEST(CalculatorTests, FrequenciesHighestCountMatchesModes)
{
	Calculator c;
	for (double v : { 1.0, 2.0, 2.0, 3.0, 3.0, 4.0 })
		c.insert(v);

	int highest = 0;
	for (const auto &entry : c.frequencies())
		highest = std::max(highest, entry.second);

	Dataset modes = c.modes();
	ASSERT_EQ(modes.length(), 2);
	for (double m : modes)
		EXPECT_EQ(c.frequencies().at(m), highest);
}

TEST(CalculatorTests, FrequenciesMissingValueIsNotInMap)
{
	Calculator c;
	c.insert(1.0);
	c.insert(3.0);
	EXPECT_EQ(c.frequencies().count(2.0), 0u);
}
