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
	return data.front();
}

double Calculator::max() const
{
	return data.back();
}

double Calculator::range() const
{
	return max() - min();
}


