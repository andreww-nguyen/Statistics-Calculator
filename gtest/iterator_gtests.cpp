#include "pch.h"
#include "Dataset.h"
#include "Exception.h"
#include "OutOfBounds.h"
#include "EmptyDataset.h"

#include <numeric>
#include <algorithm>

class IteratorTests : public ::testing::Test
{
protected:
	void SetUp() override
	{
		data.insert(1.2);
		data.insert(5.2);
		data.insert(10.7);   // sorted: 1.2, 5.2, 10.7
	}
	Dataset data;
};

TEST_F(IteratorTests, BeginPointsToFirstElement)
{
	auto it = data.begin();
	EXPECT_DOUBLE_EQ(*it, 1.2);
}

TEST_F(IteratorTests, EndPointsToOnePastEnd)
{
	auto it = data.end();
	EXPECT_EQ(it, data.end());
}

TEST_F(IteratorTests, BeginAndEndPointToSameOnEmptyDataset)
{
	Dataset data;
	EXPECT_EQ(data.begin(), data.end());
}

TEST_F(IteratorTests, PreIncrementOperator)
{
	auto it = data.begin();
	EXPECT_DOUBLE_EQ(*(++it), 5.2);
	EXPECT_DOUBLE_EQ(*(++it), 10.7);
}

TEST_F(IteratorTests, PostIncrementOperator)
{
	auto it = data.begin();
	EXPECT_DOUBLE_EQ(*(it++), 1.2);
	EXPECT_DOUBLE_EQ(*(it), 5.2);
}

TEST_F(IteratorTests, PreDecrementOperator)
{
	auto it = data.end();
	EXPECT_DOUBLE_EQ(*(--it), 10.7);
	EXPECT_DOUBLE_EQ(*(--it), 5.2);
	EXPECT_DOUBLE_EQ(*(--it), 1.2);
	EXPECT_EQ(it, data.begin());
}

TEST_F(IteratorTests, PostDecrementOpeator)
{
	auto it = data.end();
	EXPECT_EQ(it--, data.end());
	EXPECT_DOUBLE_EQ(*it, 10.7);
	it--;
	EXPECT_DOUBLE_EQ(*(it--), 5.2);
	EXPECT_DOUBLE_EQ(*it, 1.2);
}

TEST_F(IteratorTests, PlusEqualsOperator)
{
	auto it = data.begin();
	it += 1;
	EXPECT_DOUBLE_EQ(*it, 5.2);
	it += 2;
	EXPECT_EQ(it, data.end());
}

TEST_F(IteratorTests, MinusEqualsOperator)
{
	auto it = data.end();
	it -= 1;
	EXPECT_DOUBLE_EQ(*it, 10.7);
	it -= 2;
	EXPECT_DOUBLE_EQ(*it, 1.2);
	EXPECT_EQ(it, data.begin());
}

TEST_F(IteratorTests, AdditionOperator)
{
	auto it = data.begin();
	EXPECT_DOUBLE_EQ(*(it + 1), 5.2);
	EXPECT_DOUBLE_EQ(*(2 + it), 10.7);
}

TEST_F(IteratorTests, SubtractionOperator)
{
	auto it = data.end();
	EXPECT_DOUBLE_EQ(*(it - 1), 10.7);
	EXPECT_DOUBLE_EQ(*(it - 2), 5.2);
}

TEST_F(IteratorTests, DifferenceBetweenIterators)
{
	EXPECT_EQ(data.end() - data.begin(), 3);
	EXPECT_EQ(data.begin() - data.end(), -3);

	Dataset data2;
	EXPECT_EQ(data2.begin() - data2.end(), 0);
}

TEST_F(IteratorTests, SubscriptOperator)
{
	auto it = data.begin();
	EXPECT_DOUBLE_EQ(it[0], 1.2);
	EXPECT_DOUBLE_EQ(it[2], 10.7);
}

TEST_F(IteratorTests, ChangeContentsUsingIterator)
{
	auto it = data.begin();
	*it = 0.5;
	EXPECT_DOUBLE_EQ(data[0], 0.5);
}

TEST_F(IteratorTests, StdDistance)
{
	EXPECT_EQ(std::distance(data.begin(), data.end()), 3);
}

TEST_F(IteratorTests, RangeForLoopIteratesAcrossEntireDataset)
{
	std::stringstream out;
	for (double v : data)
		out << v << " ";
	EXPECT_EQ(out.str(), "1.2 5.2 10.7 ");
}

TEST_F(IteratorTests, StdAccumulate)
{
	EXPECT_DOUBLE_EQ(std::accumulate(data.begin(), data.end(), 0.0), 17.1);
}

TEST_F(IteratorTests, StdFind)
{
	auto it = std::find(data.begin(), data.end(), 5.2);
	EXPECT_EQ(it - data.begin(), 1);
}

TEST_F(IteratorTests, ConstDatasetCanBeIterated)
{
	Dataset d;
	d.insert(2.0);
	const Dataset &cd = d;
	double sum = 0;
	for (double v : cd) sum += v;
	EXPECT_DOUBLE_EQ(sum, 2.0);
}