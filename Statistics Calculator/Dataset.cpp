#include "Dataset.h"

#include <iostream>
#include <iomanip>

Dataset::Dataset()
	: count{0}, size{0}, dataPtr{nullptr}
{}

Dataset::Dataset(int size)
	: count{0}, size{size}, dataPtr{new double[size]}
{}

Dataset::Dataset(const Dataset &other)
	: count{other.count}, size{other.size}, dataPtr{new double[other.size]}
{
	for (int i = 0; i < other.count; ++i)
		dataPtr[i] = other.dataPtr[i];

	this->sort(0, count - 1);
}

Dataset::Dataset(Dataset &&other) noexcept
	: count{other.count}, size{other.size}, dataPtr{other.dataPtr}
{
	other.dataPtr = nullptr;
}

Dataset& Dataset::operator=(const Dataset& other)
{
	// check for self assignment
	if (this == &other)
		return *this;

	// copy data members
	size = other.size;
	count = other.count;

	delete[] dataPtr;
	dataPtr = new double[other.size];

	// copy the elements
	for (int i = 0; i < other.count; ++i)
		dataPtr[i] = other.dataPtr[i];

	this->sort(0, count - 1);

	return *this;
}

Dataset& Dataset::operator=(Dataset&& other) noexcept
{
	// check for self assignment
	if (this == &other)
		return *this;

	// copy data members
	size = other.size;
	count = other.count;
	delete[] dataPtr;
	dataPtr = other.dataPtr;

	other.dataPtr = nullptr;

	return *this;
}

Dataset::~Dataset()
{
	delete[] dataPtr;
}

int Dataset::length() const
{
	return count;
}

int Dataset::capacity() const
{
	return size;
}

bool Dataset::isEmpty() const
{
	return count == 0;
}

double Dataset::front() const
{
	if (isEmpty())
		throw EmptyDataset();
	
	return dataPtr[0];
}

double Dataset::back() const
{
	if (isEmpty())
		throw EmptyDataset();

	return dataPtr[count - 1];
}

void Dataset::insert(double val)
{
	// create the new dataset with one element
	if (count == 0 && size == 0)
	{
		dataPtr = new double[count + 1];
		size = 1;
		dataPtr[0] = val;
		++count;
	}
	else if (count >= size) // allocate a a new array double the size if we reached max capacity
	{
		// create a temporary pointer to the old data
		double *temp = dataPtr;

		// allocate a new array for dataPtr
		dataPtr = new double[size * 2];

		int oldPtr = 0;
		int newPtr = 0;

		// copy values that are smaller than 
		for (; oldPtr < count; oldPtr++, newPtr++)
		{
			if (temp[oldPtr] <= val)
				dataPtr[newPtr] = temp[oldPtr];
			else
				break;
		}

		// when we break out of the loop, we have reached a number that is greater than val
		// insert val and increment the newPtr
		dataPtr[newPtr++] = val;

		// continue copying the rest of the values
		for (; oldPtr < count; oldPtr++, newPtr++)
			dataPtr[newPtr] = temp[oldPtr];

		// delete the old array
		delete[] temp;
		size *= 2;
		++count;
	}
	else
	{
		// if inserted as first element
		if (count == 0)
		{
			dataPtr[0] = val;
			++count;
			return;
		}

		// find the position to insert the val
		int oldPtr = 0;
		while (oldPtr < count && dataPtr[oldPtr] <= val)
			++oldPtr;
				
		// shift the elements to the right starting from the end
		for (int newPtr = count; newPtr > oldPtr; --newPtr)
			dataPtr[newPtr] = dataPtr[newPtr - 1];

		// insert val at i, which is still at the position to insert
		dataPtr[oldPtr] = val;
		++count;
	}
}

Dataset Dataset::insertRandom(int nums_to_add, double lower_bound, double higher_bound)
{
	// create random number generator
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<double> dist(lower_bound, higher_bound);

	// allocate enough memory for the array so we don't have to keep reallocating when inserting
	Dataset inserted{ nums_to_add };

	if (count == 0)
	{
		count = nums_to_add;
		size = nums_to_add;
		dataPtr = new double[count];

		// initialize the array with random values
		for (int i = 0; i < count; i++)
		{
			double num = dist(gen);
			dataPtr[i] = num;
			inserted.insert(num);
		}

		// sort the array
		sort(0, count - 1);
	}
	else
	{
		// create a pointer to the old array
		double *temp = dataPtr;

		// create a new array with a size of count + numsToAdd 
		dataPtr = new double[count + nums_to_add];
		size += nums_to_add;

		// copy the old values over
		int i = 0;
		for (; i < count; i++)
			dataPtr[i] = temp[i];

		// reinitialize count
		count += nums_to_add;
		
		// initialize the leftover indices with random values
		for (; i < count; i++)
		{
			double num = dist(gen);
			dataPtr[i] = num;
			inserted.insert(num);
		}

		// sort the array
		sort(0, count - 1);
	}
	return inserted;
}

void Dataset::deleteVal(double val, bool all)
{
	// attempt to delete on empty data set
	if (isEmpty())
		throw EmptyDataset();

	while (true)
	{
		int index = find(val);

		// no more occurences of val
		if (index == -1)
			return;

		// delete the index
		deletePos(index);

		// return if only one deletion
		if (!all)
			return;
	}
}

Dataset Dataset::deleteRange(double startVal, double endVal)
{
	// attmept to delete on empty dataset
	if (isEmpty())
		throw EmptyDataset();

	// find the first index to start deleting from
	int low = 0;
	int high = count - 1;

	while (low <= high)
	{
		int mid = low + (high - low) / 2;
		if (startVal <= dataPtr[mid])
			high = mid - 1;
		else if (startVal > dataPtr[mid])
			low = mid + 1;
	}

	// low contains the index of the first value that is <= startVal
	int first = low;

	// find the last index to stop deleting
	low = 0;
	high = count - 1;
	while (low <= high)
	{
		int mid = low + (high - low) / 2;

		if (endVal < dataPtr[mid])
			high = mid - 1;
		else if (endVal >= dataPtr[mid])
			low = mid + 1;
	}
	// low contains the index of the first value that is >= endVal
	int last = low;

	// keep track of how many elements we deleted so far
	int numsDeleted = 0;
	int numsToDelete = last - first;

	if (numsToDelete <= 0)
		return Dataset{};

	Dataset deleted;
	// using a normal for loop where index is set to start mid and looping to endMid
	// will not work because delete shifts the indices over too
	for (int i = 0; i < numsToDelete; ++i)
	{
		deleted.insert(dataPtr[first]);
		deletePos(first);
	}

	return deleted;
}

void Dataset::erase()
{
	*this = Dataset{ size };
}

const double &Dataset::operator [](int index) const
{
	if (!inBounds(index))
		throw (OutOfBounds(index));

	return dataPtr[index];
}

Dataset::Iterator Dataset::begin()
{
	return Iterator(dataPtr);
}

Dataset::Iterator Dataset::end()
{
	return Iterator(dataPtr + count);
}

const double *Dataset::begin() const 
{
	return dataPtr;
}

const double *Dataset::end() const
{
	return dataPtr + count;
}



bool Dataset::inBounds(int index) const
{
	return index >= 0 && index < count;
}

void Dataset::sort(int low, int high)
{
	// return when our indices have crossed
	if (low >= high)
		return;

	int initialPivot = findPivot(low, high);
	int finalPivot = partition(low, initialPivot, high);

	// partition the left half
	sort(low, finalPivot - 1);

	// partition the right half
	sort(finalPivot + 1, high);
}

int Dataset::partition(int low, int pivot, int high)
{
	double pivotVal = dataPtr[pivot];
	int i = low;
	int j = high - 1;

	// swap pivot to the last element
	std::swap(dataPtr[pivot], dataPtr[high]);

	// partition the array/sub array
	while (true)
	{
		// move i to the right while it is still < pivotVal
		while (i < high && dataPtr[i] < pivotVal)
			i++;

		// move j to the left while it is still > pivotVal
		while (j > low && dataPtr[j] > pivotVal)
			j--;

		// swap if the indices have not crossed
		if (i < j)
		{
			std::swap(dataPtr[i], dataPtr[j]);
			// move i and j to the right and left respectively for the next iteration
			i++; j--;
		}
		else
			break;
	}

	// when the loop ends, everything to the left of i is < pivotVal,
	// so we swap it with the original pivotVal to put it in the correct index
	std::swap(dataPtr[i], dataPtr[high]);

	// return the index of the pivot after it has been moved to correct position
	return i;
}

int Dataset::findPivot(int low, int high)
{
	int mid = low + (high - low) / 2;

	// sort the lowest, middle, and high indices of the array
	if (dataPtr[low] > dataPtr[mid])
		std::swap(dataPtr[low], dataPtr[mid]);
	if (dataPtr[low] > dataPtr[high])
		std::swap(dataPtr[low], dataPtr[high]);
	if (dataPtr[mid] > dataPtr[high])
		std::swap(dataPtr[mid], dataPtr[high]);

	// return the middle index, which will be used as the pivot
	return mid;
}

void Dataset::deletePos(int index)
{
	// attempt to delete on empty data set
	if (isEmpty())
		throw EmptyDataset();

	// invalid index
	if (!inBounds(index))
		throw OutOfBounds(index);

	--count;
	// overwrite the position with the next index
	// the last index will be inaccessible when we loop over
	// because it is not considered in the count anymore
	for (int i = index; i < count; ++i)
		dataPtr[i] = dataPtr[i + 1];
}

int Dataset::find(double val) const
{
	int low = 0;
	int high = count - 1;

	while (low <= high)
	{
		int mid = low + (high - low) / 2;
		// val at the mid index is the val
		if (dataPtr[mid] == val)
			return mid;

		// val is less than the mid index
		if (val < dataPtr[mid])
			high = mid - 1;

		// val is greater than the mid index
		else if (val > dataPtr[mid])
			low = mid + 1;
	}

	// return invalid index if the search concluded with no match
	return -1;
}


std::ostream &operator <<(std::ostream &out, const Dataset &data)
{
	out << "[ ";
	bool first = true;
	for (double val : data)
	{
		std::ostringstream formatted;
		formatted << std::fixed << std::setprecision(3) << val;

		std::string value = formatted.str();

		value.erase(value.find_last_not_of('0') + 1, std::string::npos);

		if (value.back() == '.')
			value.pop_back();

		if (first)
		{
			out << value;
			first = false;
		}
		else
			out << std::right << std::setw(9) << value;
	}

	out << " ]";
	return out;
}