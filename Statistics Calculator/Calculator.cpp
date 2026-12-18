#include "Calculator.h"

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
	double total = 0;

	// sum all the elements together
	for (int idx = 0; idx < size(); ++idx)
		total += data[idx];

	return total;
}

double Calculator::mean() const
{
	require_at_least(1);
	return sum() / size();
}




void Calculator::require_at_least(int n) const
{
	if (size() < n)
		throw InsufficientData(n);
}


