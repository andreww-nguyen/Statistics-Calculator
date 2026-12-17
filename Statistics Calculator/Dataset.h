#pragma once

#include "OutOfBounds.h"
#include "EmptyDataset.h"

#include <random>

class Dataset
{
public:
	/**
	 * @brief constructor that constructs the object with default values
	 * @post constructs the object
	 */
	Dataset();

	/**
	 * @brief constructor that sets the capacity/ size of the Dataset
	 * 
	 * @param size the capacity to initialize the dataset with
	 * 
	 * @pre size must be a valid size to create the capacity (size > 0)
	 * @post constructs the object with the given size. elements are uninitialized
	 */
	Dataset(int size);

	
	/**
	 * @brief copy constructs this dataset with another dataset
	 * 
	 * @param other the dataset to be copied
	 * 
	 * @post this Dataset was allocated with a new array and other's dataset is left untouched
	 */
	Dataset(const Dataset &other);

	/**
	 * @brief move constructs this object with another object
	 *
	 * @param other the dataset to be moved
	 *
	 * @post this Dataset took other's dataPtr and other's dataset is left in an empty state
	 */
	Dataset(Dataset &&other) noexcept;

	/**
	 * @brief copy assigns this object with another object
	 * 
	 * @param other the object to copy assign from
	 * @return this Dataset after copying has finished
	 */
	Dataset& operator =(const Dataset& other);

	/**
	 * @brief move assigns this object from another object
	 * 
	 * @param other the object to move resources from
	 * @return this Dataset after we relocated the resources from other to *this
	 */
	Dataset& operator =(Dataset&& other) noexcept;

	/**
	 * @brief deconstructs the object
	 * 
	 * @post dataPtr is freed
	 */
	~Dataset();

	/**
	 * @brief returns the number of elements in the Dataset
	 * 
	 * @return the count private member
	 */
	int length() const;

	/**
	 * @brief returns the current capacity of the Dataset
	 * 
	 * @return the size private member
	 */
	int capacity() const;

	/**
	 * @brief checks if there are any elements in the dataset
	 * 
	 * @return a boolean statement about the state of the dataset
	 */
	bool isEmpty() const;

	/**
	 * @brief returns the first element in the dataset
	 * 
	 * @return the element at the front of the dataset
	 */
	double front() const;

	/**
	 * @brief returns the last element in the dataset
	 *
	 * @return the element at the back of the dataset
	 */
	double back() const;

	/**
	 * @brief inserts the given value into the Dataset, keeping it sorted
	 * 
	 * @param val the value to insert into the Dataset
	 * 
	 * @post: The value is in its correct location, all numbers to the left are <= and all numbers
	 * to the right are >. If inserting exceeds the current capacity, the size is doubled and 
	 * a new array is allocated.
	 */
	void insert(double val);

	/**
	 * @brief inserts numsToAdd random values into the dataset
	 * 
	 * @param numsToAdd the number of values to insert
	 * @param lower_bound the lower bound of the randomly generated elements
	 * @param upper_bound the upper bound of the randomly generated elements
	 * @return a dataset with all of the elements that were added
	 * 
	 * @pre numsToAdd must be a positive integer, lower_bound must be smaller than upper_bound
	 * @post increases the size of the array, then pushes all elements to the back. Once done, binary sort is done to
	 * keep the array in ascending order
	 */
	Dataset insertRandom(int nums_to_add, double lower_bound, double upper_bound);

	/**
	 * @brief deletes one (or all) of the given value from the array
	 * 
	 * @param val the value to delete from the array
	 * @param all a flag depending on how many of the value to delete

	 * @pre the dataset must not be empty
	 * @post one (or more) of the val elements are removed from the array 
	 */
	void deleteVal(double val, bool all);

	/**
	 * @brief deletes all values within the given range
	 * 
	 * @param startVal the value that is the least in the range
	 * @param endVal the value that is the greatest in the range
	 * @return a dataset with all of the elements that were deleted from this dataset
	 * 
	 * @pre the dataset must not be empty
	 * @post removes all elements that fall within startVal and endVal from the array
	 */
	Dataset deleteRange(double startVal, double endVal);

	/**
	 * @brief deletes all elements in the dataset
	 * 
	 * @pre the dataset must not be empty
	 * @post all of the elements in the dataset are erased. the dataset retains its capacity
	 */
	void erase();

	/**
	 * @brief returns the value at the given index
	 * 
	 * @param index the index to retrieve the value from
	 * @return returns a const & to the element for reading
	 * 
	 * @pre index must be a vaid index into the array
	 * @post the user is able to read the element at the given index
	 */
	const double &operator [](int index) const;


private:
	/**
	 * @brief determines if an index is within the bounds of the array
	 * 
	 * @param index the index to check
	 * @return a boolean statement about the validity of the index
	 */
	bool inBounds(int index) const;

	/**
	 * @brief sorts the dataset using quick sort
	 * @param low the lowest index of the given array/ subarray
	 * @param high the highest index of the given array/ subarray	 
	 * @post all elemenets in the array will be in ascending order
	 */
	void sort(int low, int high);

	/**
	 * @brief sorts/ partitions the array from lowest index to highest index around the pivot
	 * places all elements in the region smaller than the pivot to the left
	 * and all elements greater than the pivot to the right
	 * 
	 * @param low the lowest index of the given array/ subarray
	 * @param pivot the initial index of the pivot used to partition the array
	 * @param high the highest index of the given array/ subarray
	 * @return the final index of the pivot after partitioning the array/ subarray
	 * 
	 * @post all elements to the left of the pivot are <= and all elements to the right
	 * are >.
	 */
	int partition(int low, int pivot, int high);

	/**
	 * @brief uses the median of three pivot selection
	 * 
	 * @param low the first element of the given array/subarray
	 * @param high  the last element of the given array/ subarray
	 * @return the index of the pivot to use to partition the array/sub array
	 * 
	 * @post sorts the first element, middle element, and the last element in ascending order
	 */
	int findPivot(int low, int high);

	/**
	 * @brief deletes the value at the given index
	 * 
	 * @param index the index of the array to delete

	 * @pre index must be a valid index into the array
	 * @post shifts the elements to the right of the index to the left
	 */
	void deletePos(int index);

	/**
	 * @brief uses binary search to find the index of the given val, may not be the first occurence
	 * 
	 * @param val the value to search within the array
	 * @return the index of the given value. returns -1 if no match was found
	 */
	int find(double val) const;

	void find();

private:
	int count;
	int size;
	double *dataPtr;
};

