#pragma once

#include <set>

#include "Dataset.h"
#include "InsufficientData.h"
#include "UndefinedResult.h"

enum class Config
{
	Population,
	Sample
};
std::ostream &operator <<(std::ostream &out, const Config &c);

enum class QuartileIndex
{
	One,
	Two,
	Three
};

class Calculator
{
public:
	/**
	 * @brief constructor that initializes the default members
	 */
	Calculator();

	/**
	 * @brief sets the calculator configuration
	 * 
	 * @param c the new configuration to set the calculator configuration to
	 * 
	 * @post the calculator configuration is changed to c
	 */
	void setConfig(Config new_config);

	/**
	 * @brief retrieves the current configuration of the calculator
	 *
	 * @return the configuration the calculator is set to
	 */
	Config getConfig() const;

	/**
	 * @brief inserts the given value into the dataset
	 * 
	 * @param val the value to insert into the dataset
	 * 
	 * @post the value is inserted into the dataset
	 */
	void insert(double val);

	/**
	 * @brief inserts a random number of values between lower_bound and higher_bound into the dataset
	 * 
	 * @param num_of_vals the number of values to insert
	 * @param lower_bound the lowest number that can be added
	 * @param higher_bound the highest number that can be added
	 * @return a dataset with all of the values that were inserted
	 * 
	 * @pre num_of_vals must be positive
	 * @post the dataset now includes num_of_vals randomly generated values
	 */
	Dataset insertRandom(int num_of_vals, double lower_bound, double higher_bound);

	/**
	 * @brief returns the first element in the dataset
	 * 
	 * @return the smallest value in teh dataset
	 * 
	 * @pre there must be at least 1 element in the dataset
	 */
	double min() const;

	/**
	 * @brief returns the last element in the dataset
	 * 
	 * @return the largest value in the dataset
	 * 
	 * @pre there must be at least 1 element in the dataset
	 */
	double max() const;

	/**
	 * @brief returns the range of the dataset
	 * 
	 * @return the range, which is the value obtained from subtracting the min from the max
	 */
	double range() const;

	/**
	 * @brief returns the number of elements in the dataset
	 * 
	 * @return the number of elements in the dataset
	 */
	int size() const;

	/**
	 * @brief adds all the elements together and returns the total
	 * 
	 * @return the sum of all the elements in the dataset
	 */
	double sum() const;

	/**
	 * @brief divides the sum of the elements by the size
	 * 
	 * @return the mean of the dataset
	 * 
	 * @pre there must be at least 1 element in the dataset
	 */
	double mean() const;


	/**
	 * @brief calculates the median of the dataset
	 * 
	 * @return the median of the dataset
	 * 
	 * @pre there must be at least 1 element in the dataset
	 */
	double median() const;

	/**
	 * @brief determines which element occurs the most frequently. can have more than 1 mode
	 *
	 * @return the mode of the dataset
	 */
	Dataset modes() const;


	/**
	 * @brief caluclates the variance of the dataset
	 *
	 * @return the variance of the dataset
	 *
	 * @pre population var requires 1 element, sample var requires 2 elements
	 */
	double variance() const;

	/**
	 * @brief finds the standard deviation of the dataset 
	 * 
	 * @return the standard deviation
	 * 
	 * @pre population std requires 1 element, sample std requires 2 elements
	 */
	double standard_deviation() const;

	/**
	 * @brief calculates the midrange of the dataset
	 * 
	 * @return the midrange of the dataset
	 * 
	 * @pre the dataset must have at least 1 element
	 */
	double midrange() const;

	/**
	 * @brief calculates q1 and q3 of the dataset
	 * 
	 * @return a dataset containing the quartiles. [0] will contain q1 and [1] will contain q3
	 */
	Dataset quartiles() const;

	/**
	 * @brief calculates the interquartile range by subtracting Q1 from Q3
	 * 
	 * @return the interquartile range
	 * 
	 * @pre the dataset must contain at least 3 elements
	 */
	double interquartile_range() const;

	/**
	 * @brief uses the 1.5IQR rule to find any outliers in teh dataset
	 * 
	 * @return a set containing any outliers that were found
	 * 
	 * @pre requires at least 3 elements because we need to find the IQR
	 */
	std::set<double> outliers() const;

	/**
	 * @brief finds the sum of squares of the dataset
	 * 
	 * @return the sum of squares
	 * 
	 * @pre requires at least 1 element for the mean
	 */
	double sum_of_squared_differences() const;

	/**
	 * @brief 
	 * @return 
	 */
	double mean_absolute_deviation() const;

	/**
	 * @brief 
	 * @return 
	 */
	double root_mean_square() const;

	/**
	 * @brief 
	 * @return 
	 */
	double standard_error_mean() const;

	/**
	 * @brief 
	 * @return 
	 */
	double skewness() const;

	/**
	 * @brief 
	 * @return 
	 */
	double kurtosis() const;

	/**
	 * @brief 
	 * @return 
	 */
	double kurtosis_excess() const;

	double coefficient_of_variation() const;

	double relative_standard_deviation() const;

private:
	/**
	 * @brief checks whether there is sufficient number of elements in the dataset depending on the operation.
	 * If insufficient number of elements, throws InsufficientData object
	 * 
	 * @param n the number of elements needed for the calculation
	 * 
	 * @pre n must be a positive integer
	 */
	void require_at_least(int n) const;

	/**
	 * @brief find the quartile depending on the parameter passed in
	 * 
	 * @param q_index the quartile to find, One for Q1, Two for median, Three for Q3
	 * @return the value corresponding to the quartile
	 * 
	 * @pre the median requires at least 1 element, Q1 and Q3 require at least 3 elements
	 */
	double find_quartile(QuartileIndex q_index) const;

	/**
	 * @brief checks if there is an even or odd number of elements in the dataset
	 * 
	 * @return a boolean statement regarding the number of elements in the dataset
	 */
	bool is_even() const;

private:
	Dataset data;
	Config calc_config = Config::Population;
};

