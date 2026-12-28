#include "Calculator.h"

#include <iostream>
#include <map>
#include <algorithm>
#include <numeric>
#include <cmath>

Calculator::Calculator()
	: calc_config{ Config::Population }
{}

void Calculator::setConfig(Config new_config)
{
	calc_config = new_config;
}

Config Calculator::getConfig() const
{
	return calc_config;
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
	return find_quartile(QuartileIndex::Two);
}

Dataset Calculator::modes() const
{
	int highestFreq = 0;
	std::map<double, int> freqs;

	for (double val : data)
	{
		// add or increment the frequency of the element
		int freq = ++freqs[val];
		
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

double Calculator::variance() const
{
	// verify the correct size
	if (calc_config == Config::Population)
		require_at_least(1);
	else
		require_at_least(2);

	double ssd = sum_of_squared_differences();

	// divide by by the count depending on the configuratrion
	if (calc_config == Config::Population)
		return ssd / size();
	else
		return ssd / (size() - 1);
}

double Calculator::standard_deviation() const
{
	return sqrt(variance());
}

double Calculator::midrange() const
{
	return (min() + max()) / 2;
}

Dataset Calculator::quartiles() const
{
	Dataset quartiles;
	quartiles.insert(find_quartile(QuartileIndex::One));
	quartiles.insert(find_quartile(QuartileIndex::Three));

	return quartiles;
}

double Calculator::interquartile_range() const
{
	double Q1 = find_quartile(QuartileIndex::One);
	double Q3 = find_quartile(QuartileIndex::Three);

	return Q3 - Q1;
}

std::set<double> Calculator::outliers() const
{
	double Q1 = find_quartile(QuartileIndex::One);
	double Q3 = find_quartile(QuartileIndex::Three);
	double IQR = interquartile_range();

	// use the 1.5IQR Rule
	// x < Q1 - 1.5IQR
	double lower_fence = Q1 - 1.5 * IQR;

	// x > Q3 + 1.5IQR
	double upper_fence = Q3 + 1.5 * IQR;

	// loop through the dataset and find any outliers
	std::set<double> outliers;
	for (double val : data)
	{
		if (val < lower_fence || val > upper_fence)
			outliers.insert(val);
	}

	return outliers;
}

double Calculator::sum_of_squared_differences() const
{
	double ssd { 0 }; // sum of squared differences
	double mean { this->mean() };

	// calculate the sum of squared differences
	// summation of each value subtracted by the mean
	for (double val : data)
		ssd += (val - mean) * (val - mean);

	return ssd;
}

double Calculator::mean_absolute_deviation() const
{
	double mad { 0 }; // mean absolute deviation
	double mean { this->mean() };

	// calculate the mean absolute deviation
	// summation of the absolute value of each value subtracted by the mean
	for (double val : data)
		mad += std::abs(val - mean);

	return mad / size();
}

double Calculator::root_mean_square() const
{
	require_at_least(1);

	double rms { 0 }; // root mean square

	// summation of all the elements squared
	for (double val : data)
		rms += val * val;

	return std::sqrt(rms / size());
}

double Calculator::standard_error_mean() const
{
	return standard_deviation() / std::sqrt(size());
}

double Calculator::skewness() const
{
	require_at_least(calc_config == Config::Population ? 1 : 3);

	int n = size();
	double mean = this->mean();
	double standard_deviation = this->standard_deviation();

	if (standard_deviation == 0)
		throw UndefinedResult();

	switch (calc_config)
	{
		case Config::Population: // population configuration
		{
			double summation { 0 };

			for (double val : data)
				summation += std::pow(val - mean, 3);

			return summation / (n * std::pow(standard_deviation, 3));

		}

		case Config::Sample:
		{
			double summation { 0 };

			for (double val : data)
				summation += std::pow((val - mean) / standard_deviation, 3);

			return (static_cast<double>(n) / ((n - 1) * (n - 2))) * summation;
		}
	}
	return 0.0;
}

double Calculator::kurtosis() const
{
	require_at_least(calc_config == Config::Population ? 1 : 4);

	int n = size();
	double mean = this->mean();
	double standard_deviation = this->standard_deviation();

	if (standard_deviation == 0)
		throw UndefinedResult();

	switch (calc_config)
	{
		case Config::Population: // population configuration
		{
			double summation { 0 };

			for (double val : data)
				summation += std::pow(val - mean, 4);

			return summation / (n * std::pow(standard_deviation, 4));

		}

		case Config::Sample:
		{
			double summation { 0 };

			for (double val : data)
				summation += std::pow((val - mean) / standard_deviation, 4);

			return ((static_cast<double>(n) * (n + 1)) / ((n - 1) * (n - 2) * (n - 3))) * summation;
		}
	}
	return 0.0;
}

double Calculator::kurtosis_excess() const
{
	switch (calc_config)
	{
		case Config::Population:
			return kurtosis() - 3;

		case Config::Sample:
		{
			int n = size();
			return kurtosis() - ((3 * std::pow(n - 1, 2)) / ((n - 2) * (n - 3)));
		}
	}
}

double Calculator::coefficient_of_variation() const
{
	if (mean() == 0)
		throw UndefinedResult();
	return standard_deviation() / mean();
}

double Calculator::relative_standard_deviation() const
{
	return 100 * coefficient_of_variation();
}




void Calculator::require_at_least(int n) const
{
	if (size() < n)
		throw InsufficientData(n);
}

double Calculator::find_quartile(QuartileIndex q_index) const
{
	int mid = (size() + 1) / 2 - 1; // subtract 1 because of 0 indexing

	switch (q_index)
	{
		case QuartileIndex::One: // q1 (25th percentile)
		{
			require_at_least(3);

			Calculator left_half;
			if (is_even())
			{
				for (int i = 0; i <= mid; i++) // mid corresponds to the index right before the median (floor of the median index)
					left_half.insert(data[i]);
			}
			else // odd size dataset
			{
				for (int i = 0; i < mid; i++) // copies everything from [0] to right before median
					left_half.insert(data[i]);
			}
			return left_half.find_quartile(QuartileIndex::Two); // return the median of the left half
		}

		case QuartileIndex::Two: // median (50th percentile)
		{
			require_at_least(1);
			// find the middle element(s)
			if (is_even()) // even elements
			{
				// find the average of the two middle elements
				return (data[mid] + data[mid + 1]) / 2.0;
			}

			// median is the middle element of a dataset with odd number of elements
			return data[mid];
		}

		case QuartileIndex::Three: // q3 (75th percentile)
		{
			require_at_least(3);

			Calculator right_half;
			for (int i = mid + 1; i < size(); ++i) // mid + 1 is the index after the median (ceiling of the median index)
				right_half.insert(data[i]);

			return right_half.find_quartile(QuartileIndex::Two); // return the median of the right half
		}
	}
}

bool Calculator::is_even() const
{
	return size() % 2 == 0;
}

std::ostream &operator <<(std::ostream &out, const Config &c)
{
	switch (c)
	{
		case Config::Population:
			return out << "Population\n";
		case Config::Sample:
			return out << "Sample\n";
	}
}


