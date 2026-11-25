#pragma once

#include "OutOfBounds.h"

#include <iosfwd>
#include <random>

class Dataset
{
public:
	Dataset();
	Dataset(int size);
	// Dataset(const Dataset &p_Other);
	// Dataset(Dataset &&p_Other);
	~Dataset();

	int length() const;
	int capacity() const;
	void insert(double val);
	void insertRandom(int numsToAdd);
	void deletePos(int index);

	double &operator [](int index);
	const double &operator [](int index) const;

private:
	bool inBounds(int index) const;
	/**
	 * @brief sorts the dataset using quick sort
	 * @param low the lowest index of the given array/ subarray
	 * @param high the highest index of the given array/ subarray
	 */
	void quickSort(int low, int high);

	/**
	 * @brief sorts/ partitions the array from lowest index to highest index around the pivot
	 * places all elements in the region smaller than the pivot to the left
	 * and all elements greater than the pivot to the right
	 * @param low the lowest index of the given array/ subarray
	 * @param pivot the initial index of the pivot used to partition the array
	 * @param high the highest index of the given array/ subarray
	 * @return the final index of the pivot after partitioning the array/ subarray
	 */
	int partition(int low, int pivot, int high);

	/**
	 * @brief 
	 * @param low 
	 * @param high 
	 * @return the index of the pivot to use to partition the array/sub array
	 */
	int findPivot(int low, int high);

private:
	int count;
	int size;
	double *dataPtr;
};

