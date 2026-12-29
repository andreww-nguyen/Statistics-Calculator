#include "pch.h"
#include "Dataset.h"
#include "Exception.h"
#include "OutOfBounds.h"
#include "EmptyDataset.h"

TEST(DatasetTests, Constructor)
{
	Dataset data;
	EXPECT_EQ(data.length(), 0);
	EXPECT_EQ(data.capacity(), 0);
}

TEST(DatasetTests, SizeConstructor)
{
	Dataset data{10};
	EXPECT_EQ(data.length(), 0);
	EXPECT_EQ(data.capacity(), 10);
}

TEST(DatasetTests, CopyConstructorMakesDeepCopy)
{
	Dataset data;
	data.insert(5.0);
	data.insert(3.0);
	data.insert(-10);
	EXPECT_EQ(data.length(), 3);
	EXPECT_EQ(data.capacity(), 4);

	Dataset copy{data};
	EXPECT_EQ(copy.length(), data.length());
	EXPECT_EQ(copy.capacity(), data.capacity());

	EXPECT_DOUBLE_EQ(copy[0], -10);
	EXPECT_DOUBLE_EQ(copy[1], 3);
	EXPECT_DOUBLE_EQ(copy[2], 5);
}

TEST(DatasetTests, ChangingCopyDoesNotModifyOriginal)
{
	Dataset data;
	data.insert(5.0);
	data.insert(3.0);
	data.insert(-10);
	EXPECT_EQ(data.length(), 3);
	EXPECT_EQ(data.capacity(), 4);

	Dataset copy{data};
	EXPECT_EQ(copy.length(), data.length());
	EXPECT_EQ(copy.capacity(), data.capacity());

	EXPECT_DOUBLE_EQ(copy[0], -10);
	EXPECT_DOUBLE_EQ(copy[1], 3);
	EXPECT_DOUBLE_EQ(copy[2], 5);

	copy.insert(13.0);
	EXPECT_NE(copy.length(), data.length());
	EXPECT_DOUBLE_EQ(copy[3], 13);
	EXPECT_ANY_THROW(data[3]);
}

TEST(DatasetTests, CopyAssignment)
{
	Dataset data;
	data.insert(5.0);
	data.insert(3.0);
	data.insert(-10);

	EXPECT_EQ(data.length(), 3);
	EXPECT_DOUBLE_EQ(data[0], -10);
	EXPECT_DOUBLE_EQ(data[1], 3);
	EXPECT_DOUBLE_EQ(data[2], 5);

	Dataset data2;
	data2.insert(2.2);
	data = data2;

	EXPECT_EQ(data.length(), 1);
	EXPECT_DOUBLE_EQ(data[0], 2.2);
}

TEST(DatasetTests, CopyAssignmentTo0ElemDataset)
{
	Dataset data;
	data.insert(5.0);
	data.insert(3.0);
	data.insert(-10);

	EXPECT_EQ(data.length(), 3);
	EXPECT_EQ(data.capacity(), 4);
	EXPECT_DOUBLE_EQ(data[0], -10);
	EXPECT_DOUBLE_EQ(data[1], 3);
	EXPECT_DOUBLE_EQ(data[2], 5);

	Dataset data2{ 10 };
	data = data2;

	EXPECT_EQ(data.length(), 0);
	EXPECT_EQ(data.capacity(), 10);
	EXPECT_ANY_THROW(data[0]);
}

TEST(DatasetTests, InsertExpandsDataset)
{
	Dataset data;
	data.insert(3.0);
	EXPECT_EQ(data.capacity(), 1);
	EXPECT_EQ(data.length(), 1);
	EXPECT_DOUBLE_EQ(data[0], 3.0);

	data.insert(1.0);
	EXPECT_EQ(data.capacity(), 2);
	EXPECT_EQ(data.length(), 2);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 3.0);

	data.insert(2.0);
	EXPECT_EQ(data.length(), 3);
	EXPECT_EQ(data.capacity(), 4);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 2.0);
	EXPECT_DOUBLE_EQ(data[2], 3.0);

	EXPECT_ANY_THROW(data[3]);
	// EXPECT_ANY_THROW(data[-1] = 5.0);
}

TEST(DatasetTests, InsertWhenCountSmallerThanSize)
{
	Dataset data{2};
	EXPECT_EQ(data.length(), 0);
	EXPECT_EQ(data.capacity(), 2);

	data.insert(5.5);
	EXPECT_EQ(data.length(), 1);
	EXPECT_EQ(data.capacity(), 2);
	EXPECT_DOUBLE_EQ(data[0], 5.5);

	data.insert(2.5);
	EXPECT_EQ(data.length(), 2);
	EXPECT_EQ(data.capacity(), 2);
	EXPECT_DOUBLE_EQ(data[0], 2.5);
	EXPECT_DOUBLE_EQ(data[1], 5.5);

	data.insert(0.0);
	EXPECT_EQ(data.length(), 3);
	EXPECT_EQ(data.capacity(), 4);

	EXPECT_DOUBLE_EQ(data[0], 0.0);
	EXPECT_DOUBLE_EQ(data[1], 2.5);
	EXPECT_DOUBLE_EQ(data[2], 5.5);
	EXPECT_ANY_THROW(data[3]);
	EXPECT_ANY_THROW(data[4]);
}

TEST(DatasetTests, InsertRandomReturnsDataset)
{
	Dataset data;
	Dataset inserted = data.insertRandom(2, 0, 5);

	EXPECT_EQ(inserted.length(), 2);
	EXPECT_EQ(inserted.capacity(), 2);

	EXPECT_GT(inserted[0], 0);
	EXPECT_GT(inserted[1], 0);

	EXPECT_LE(inserted[0], 5);
	EXPECT_LE(inserted[1], 5);
}

TEST(DatasetTests, InsertRandomOnEmptyDatasetExpandsOriginal)
{
	Dataset data;
	EXPECT_EQ(data.length(), 0);
	Dataset inserted = data.insertRandom(2, 0, 5);

	EXPECT_EQ(data.length(), 2);
	EXPECT_EQ(data.capacity(), 2);

	EXPECT_GT(data[0], 0);
	EXPECT_GT(data[1], 0);

	EXPECT_LE(data[0], 5);
	EXPECT_LE(data[1], 5);
}

TEST(DatasetTests, InsertRandomOnExistingDatasetSortsDataset)
{
	Dataset data;
	data.insert(-2);
	data.insert(-1);
	EXPECT_EQ(data.length(), 2);
	EXPECT_EQ(data.capacity(), 2);

	Dataset inserted = data.insertRandom(3, -10, 10);

	for (int i = 1; i < data.length(); i++)
		EXPECT_GE(data[i], data[i - 1]);

	EXPECT_EQ(data.length(), 5);
	EXPECT_EQ(data.capacity(), 5);
}

TEST(DatasetTests, OperatorIndex)
{
	Dataset data;
	data.insert(0);
	data.insert(1);
	data.insert(2);
	EXPECT_DOUBLE_EQ(data[0], 0.0);
	EXPECT_DOUBLE_EQ(data[1], 1.0);
	EXPECT_DOUBLE_EQ(data[2], 2.0);

	EXPECT_ANY_THROW(data[3]);
	// EXPECT_ANY_THROW(data[-1] = 5.0);
}

TEST(DatasetTests, DeleteValOnEmptyDataset)
{
	Dataset data;
	EXPECT_ANY_THROW(data.deleteVal(10.0, true));
	EXPECT_ANY_THROW(data.deleteVal(10.0, false));
}
TEST(DatasetTests, DeleteOneValAtBeginning)
{
	Dataset data{7};
	data.insert(1.0);
	data.insert(1.0);
	data.insert(1.5);
	data.insert(1.5);
	data.insert(2.0);
	data.insert(2.0);

	EXPECT_EQ(data.length(), 6);
	EXPECT_EQ(data.capacity(), 7);

	data.deleteVal(1.0, false);
	EXPECT_EQ(data.length(), 5);
	EXPECT_EQ(data.capacity(), 7);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 1.5);
	EXPECT_DOUBLE_EQ(data[2], 1.5);
	EXPECT_DOUBLE_EQ(data[3], 2.0);
	EXPECT_DOUBLE_EQ(data[4], 2.0);
}

TEST(DatasetTests, DeleteMultipleValAtBeginning)
{
	Dataset data{7};
	data.insert(1.0);
	data.insert(1.0);
	data.insert(1.5);
	data.insert(1.5);
	data.insert(2.0);
	data.insert(2.0);

	EXPECT_EQ(data.length(), 6);
	EXPECT_EQ(data.capacity(), 7);

	data.deleteVal(1.0, true);
	EXPECT_EQ(data.length(), 4);
	EXPECT_EQ(data.capacity(), 7);
	EXPECT_DOUBLE_EQ(data[0], 1.5);
	EXPECT_DOUBLE_EQ(data[1], 1.5);
	EXPECT_DOUBLE_EQ(data[2], 2.0);
	EXPECT_DOUBLE_EQ(data[3], 2.0);
}

TEST(DatasetTests, DeleteOneValInMiddle)
{
	Dataset data{7};
	data.insert(1.0);
	data.insert(1.0);
	data.insert(1.5);
	data.insert(1.5);
	data.insert(2.0);
	data.insert(2.0);

	EXPECT_EQ(data.length(), 6);
	EXPECT_EQ(data.capacity(), 7);

	data.deleteVal(1.5, false);
	EXPECT_EQ(data.length(), 5);
	EXPECT_EQ(data.capacity(), 7);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 1.0);
	EXPECT_DOUBLE_EQ(data[2], 1.5);
	EXPECT_DOUBLE_EQ(data[3], 2.0);
	EXPECT_DOUBLE_EQ(data[4], 2.0);
}

TEST(DatasetTests, DeleteMultipleValInMiddle)
{
	Dataset data{7};
	data.insert(1.0);
	data.insert(1.0);
	data.insert(1.5);
	data.insert(1.5);
	data.insert(2.0);
	data.insert(2.0);

	EXPECT_EQ(data.length(), 6);
	EXPECT_EQ(data.capacity(), 7);

	data.deleteVal(1.5, true);
	EXPECT_EQ(data.length(), 4);
	EXPECT_EQ(data.capacity(), 7);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 1.0);
	EXPECT_DOUBLE_EQ(data[2], 2.0);
	EXPECT_DOUBLE_EQ(data[3], 2.0);
}

TEST(DatasetTests, DeleteOneValAtEnd)
{
	Dataset data{7};
	data.insert(1.0);
	data.insert(1.0);
	data.insert(1.5);
	data.insert(1.5);
	data.insert(2.0);
	data.insert(2.0);

	EXPECT_EQ(data.length(), 6);
	EXPECT_EQ(data.capacity(), 7);

	data.deleteVal(2.0, false);
	EXPECT_EQ(data.length(), 5);
	EXPECT_EQ(data.capacity(), 7);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 1.0);
	EXPECT_DOUBLE_EQ(data[2], 1.5);
	EXPECT_DOUBLE_EQ(data[3], 1.5);
	EXPECT_DOUBLE_EQ(data[4], 2.0);
}

TEST(DatasetTests, DeleteMultipleValAtEnd)
{
	Dataset data{7};
	data.insert(1.0);
	data.insert(1.0);
	data.insert(1.5);
	data.insert(1.5);
	data.insert(2.0);
	data.insert(2.0);

	EXPECT_EQ(data.length(), 6);
	EXPECT_EQ(data.capacity(), 7);

	data.deleteVal(2.0, true);
	EXPECT_EQ(data.length(), 4);
	EXPECT_EQ(data.capacity(), 7);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 1.0);
	EXPECT_DOUBLE_EQ(data[2], 1.5);
	EXPECT_DOUBLE_EQ(data[3], 1.5);

	EXPECT_ANY_THROW(data[4]);
}

TEST(DatasetTests, DeleteInRangeOnEmptyDataset)
{
	Dataset data{10};
	EXPECT_ANY_THROW(data.deleteRange(-100, 100));
}

TEST(DatasetTests, DeleteOneValueInRangeBeginning)
{
	Dataset data{4};
	data.insert(1.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);

	EXPECT_EQ(data.length(), 4);
	data.deleteRange(-100, 2.0);

	EXPECT_EQ(data.length(), 3);
	EXPECT_DOUBLE_EQ(data[0], 5.0);
	EXPECT_DOUBLE_EQ(data[1], 5.5);
	EXPECT_DOUBLE_EQ(data[2], 6.0);

	Dataset data2{5};
	data2.insert(1.0);
	data2.insert(4.0);
	data2.insert(6.0);
	data2.insert(10.5);
	data2.insert(15.5);

	data2.deleteRange(0.0, 3.5);

	EXPECT_EQ(data2.length(), 4);
	EXPECT_DOUBLE_EQ(data2[0], 4.0);
	EXPECT_DOUBLE_EQ(data2[1], 6.0);
	EXPECT_DOUBLE_EQ(data2[2], 10.5);
	EXPECT_DOUBLE_EQ(data2[3], 15.5);
}

TEST(DatasetTests, DeleteMultipleValueInRangeBeginning)
{
	Dataset data{4};
	data.insert(1.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);

	EXPECT_EQ(data.length(), 4);
	data.deleteRange(-100, 5.0);

	EXPECT_EQ(data.length(), 2);
	EXPECT_DOUBLE_EQ(data[0], 5.5);
	EXPECT_DOUBLE_EQ(data[1], 6.0);

	Dataset data2{5};
	data2.insert(1.0);
	data2.insert(4.0);
	data2.insert(6.0);
	data2.insert(10.5);
	data2.insert(15.5);

	data2.deleteRange(0.0, 5.5);

	EXPECT_EQ(data2.length(), 3);
	EXPECT_DOUBLE_EQ(data2[0], 6.0);
	EXPECT_DOUBLE_EQ(data2[1], 10.5);
	EXPECT_DOUBLE_EQ(data2[2], 15.5);
}

TEST(DatasetTests, DeleteOneValInRangeInMiddle)
{
	Dataset data{4};
	data.insert(1.0);
	data.insert(5.0);
	data.insert(10.0);
	data.insert(13.0);

	EXPECT_EQ(data.length(), 4);

	data.deleteRange(2.0, 9.0);
	EXPECT_EQ(data.length(), 3);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 10.0);
	EXPECT_DOUBLE_EQ(data[2], 13.0);
}

TEST(DatasetTests, DeleteMultipleValInRangeInMiddle)
{
	Dataset data{4};
	data.insert(1.0);
	data.insert(5.0);
	data.insert(7.0);
	data.insert(10.0);
	data.insert(13.0);

	EXPECT_EQ(data.length(), 5);

	data.deleteRange(2.0, 9.0);
	EXPECT_EQ(data.length(), 3);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 10.0);
	EXPECT_DOUBLE_EQ(data[2], 13.0);
}

TEST(DatasetTests, DeleteOneValueAtEnd)
{
	Dataset data{4};
	data.insert(1.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);

	EXPECT_EQ(data.length(), 4);
	data.deleteRange(5.75, 10.0);

	EXPECT_EQ(data.length(), 3);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 5.0);
	EXPECT_DOUBLE_EQ(data[2], 5.5);
}

TEST(DatasetTests, DeleteMultipleValueInRangeNotIncludingLast)
{
	Dataset data{4};
	data.insert(1.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);

	EXPECT_EQ(data.length(), 4);
	data.deleteRange(5.0, 5.5);

	EXPECT_EQ(data.length(), 2);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 6.0);
}

TEST(DatasetTests, DeleteMultipleValuesInRangeIncludingLast)
{
	Dataset data{4};
	data.insert(1.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);

	EXPECT_EQ(data.length(), 4);
	data.deleteRange(5.0, 7.0);

	EXPECT_EQ(data.length(), 1);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
}

TEST(DatasetTests, DeleteRangeIncludesVal)
{
	Dataset data{5};
	data.insert(1.0);
	data.insert(3.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);

	EXPECT_EQ(data.length(), 5);
	data.deleteRange(5.0, 6.0);

	EXPECT_EQ(data.length(), 2);
	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 3.0);
}

TEST(DatasetTests, DeleteRangeDoesNotIncludeAnyInRange)
{
	Dataset data{5};
	data.insert(1.0);
	data.insert(3.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);

	EXPECT_EQ(data.length(), 5);
	data.deleteRange(-10.0, 0.0);
	EXPECT_EQ(data.length(), 5);

	EXPECT_DOUBLE_EQ(data[0], 1.0);
	EXPECT_DOUBLE_EQ(data[1], 3.0);
	EXPECT_DOUBLE_EQ(data[2], 5.0);
	EXPECT_DOUBLE_EQ(data[3], 5.5);
	EXPECT_DOUBLE_EQ(data[4], 6.0);
}

TEST(DatasetTests, DeleteRangeReturnsEmptyDatasetWhenNoNumsInRange)
{
	Dataset data{ 5 };
	data.insert(1.0);
	data.insert(3.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);

	EXPECT_EQ(data.length(), 5);
	Dataset deleted = data.deleteRange(-10.0, 0.0);
	EXPECT_EQ(data.length(), 5);
	EXPECT_EQ(deleted.length(), 0);
}

TEST(DatasetTests, DeleteRangeReturnsDatasetWithOneElem)
{
	Dataset data{ 4 };
	data.insert(1.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);

	EXPECT_EQ(data.length(), 4);
	Dataset deleted = data.deleteRange(5.75, 10.0);
	EXPECT_EQ(data.length(), 3);
	EXPECT_EQ(deleted.length(), 1);
	EXPECT_DOUBLE_EQ(deleted[0], 6.0);
}

TEST(DatasetTests, DeleteRangeReturnsDatasetWithMultipleElems)
{
	Dataset data{ 4 };
	data.insert(1.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);

	EXPECT_EQ(data.length(), 4);
	Dataset deleted = data.deleteRange(3.0, 7.0);
	EXPECT_EQ(data.length(), 1);

	EXPECT_EQ(deleted.length(), 3);
	EXPECT_DOUBLE_EQ(deleted[0], 5);
	EXPECT_DOUBLE_EQ(deleted[1], 5.5);
	EXPECT_DOUBLE_EQ(deleted[2], 6);

}

TEST(DatasetTests, EraseKeepsCapacity)
{
	Dataset data{ 5 };
	data.insert(1.0);
	data.insert(3.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);
	EXPECT_EQ(data.length(), 5);

	data.erase();
	EXPECT_EQ(data.length(), 0);
	EXPECT_EQ(data.capacity(), 5);
}

TEST(DatasetTests, FrontReturnsTheFirstElement)
{
	Dataset data{ 5 };
	EXPECT_ANY_THROW(data.front());

	data.insert(1.0);
	data.insert(3.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);
	EXPECT_DOUBLE_EQ(data.front(), 1);
}

TEST(DatasetTests, BackReturnsTheLastElement)
{
	Dataset data{ 5 };
	EXPECT_ANY_THROW(data.back());

	data.insert(1.0);
	data.insert(3.0);
	data.insert(5.0);
	data.insert(5.5);
	data.insert(6.0);
	EXPECT_DOUBLE_EQ(data.back(), 6);
}

TEST(DatasetTests, BackAndFrontReturnSameElementOnOneElementArray)
{
	Dataset data{ 5 };
	EXPECT_ANY_THROW(data.back());
	EXPECT_ANY_THROW(data.front());
	data.insert(1.2);
	EXPECT_DOUBLE_EQ(data.front(), 1.2);
	EXPECT_DOUBLE_EQ(data.front(), data.back());
}


TEST(DatasetTests, DisplaysWholeNumbersWithoutDecimals)
{
	Dataset data;
	data.insert(10);
	data.insert(25);
	data.insert(100);

	std::ostringstream out;
	out << data;

	EXPECT_EQ(out.str(), "       10       25      100");
}

TEST(DatasetTests, HandlesEmptyDataset)
{
	Dataset data {};

	std::ostringstream out;
	out << data;

	EXPECT_TRUE(out.str().empty());
}

TEST(DatasetTests, DisplaysDecimalsWithPrecisionThree)
{
	Dataset data;
	data.insert(10.10198238);
	data.insert(25.1927581);
	data.insert(100.87543753);

	std::ostringstream out;
	out << data;

	EXPECT_EQ(out.str(), "   10.102   25.193  100.875");
}

TEST(DatasetTests, RemovesTrailingZerosFromDecimal)
{
	Dataset data;
	data.insert(10.100);
	data.insert(25.300);
	data.insert(100.39000);

	std::ostringstream out;
	out << data;

	EXPECT_EQ(out.str(), "     10.1     25.3   100.39");
}