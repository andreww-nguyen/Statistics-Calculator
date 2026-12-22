#include "Calculator.h"

#include <map>
#include <algorithm>
#include <numeric>

Calculator::Calculator()
	: calc_config{ Config::Population }
{}

void Calculator::setConfig(Config new_config)
{
	calc_config = new_config;
}

void Calculator::insert(double val)
{
	data.insert(val);
}

Dataset Calculator::insertRandom(int num_of_vals, double lower_bound, double higher_bound)
{
	return data.insertRandom(num_of_vals, lower_bound, higher_bound);
}

double Calculator::min() const
{
	require_at_least(1);
	return data.front();
}

double Calculator::max() const
{
	require_at_least(1);
	return data.back();
}

double Calculator::range() const
{
	require_at_least(1);
	return max() - min();
}

int Calculator::size() const
{
	return data.length();
}

double Calculator::sum() const
{
	double total = std::accumulate(data.begin(), data.end(), 0.0);
	return total;
}

double Calculator::mean() const
{
	require_at_least(1);
	return sum() / size();
}

double Calculator::median() const
{
	require_at_least(1);

	// find the middle element(s)
	int mid = (size() + 1) / 2 - 1; // subtract 1 because of 0 indexing
	if (size() % 2 == 0) // even elements
	{
		// find the average of the two middle elements
		return (data[mid] + data[mid + 1]) / 2.0;
	}

	// median is the middle element of a dataset with odd number of elements
	return data[mid];
}

Dataset Calculator::modes() const
{
	int highestFreq = 0;
	std::map<double, int> freqs;

	for (int i = 0; i < size(); ++i)
	{
		// add or increment the frequency of the element
		int freq = ++freqs[data[i]];
		
		// compare the frequency with the highest frequency seen so far
		if (freq > highestFreq)
			highestFreq = freq;
	}

	Dataset modes;
	for (auto it = freqs.begin(); it != freqs.end(); ++it)
		if (it->second == highestFreq) // if the value has a freqneucy matching the highest frequency, insert into modes
			modes.insert(it->first);

	return modes;
}

//double Calculator::standard_deviation() const
//{
//
//	if (calc_config == Config::Population)
//	{
//		for (int i = 0;)
//	}
//}



void Calculator::require_at_least(int n) const
{
	if (size() < n)
		throw InsufficientData(n);
}


