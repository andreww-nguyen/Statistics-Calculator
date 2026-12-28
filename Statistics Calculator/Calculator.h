#pragma once

#include <map>
#include <set>

#include "Dataset.h"
#include "InsufficientData.h"
#include "UndefinedResult.h"

/**
 * @enum Config
 * @brief Selects whether the calculator treats its data as a population or a sample.
 */
enum class Config
{
	Population, ///< Divide by n (the data is the whole population)
	Sample      ///< Divide by n - 1 and use the sample formulas (the data is a sample)
};

/**
 * @brief      Prints the name of a configuration.
 *
 * @param out  The stream to write to.
 * @param c    The configuration to print.
 * @return     The stream, so calls can be chained.
 *
 * @post "Population\n" or "Sample\n" has been written to out.
 */
std::ostream &operator <<(std::ostream &out, const Config &c);

/**
 * @enum QuartileIndex
 * @brief Identifies which quartile find_quartile() should compute.
 */
enum class QuartileIndex
{
	One,   // First quartile, Q1 (25th percentile)
	Two,   // Second quartile, the median (50th percentile)
	Three  // Third quartile, Q3 (75th percentile)
};

/**
 * @class Calculator
 * @brief Computes descriptive statistics for a dataset of numbers.
 *
 * Values are kept in sorted order. Functions that depend on the configuration
 * (variance, standard deviation, skewness, kurtosis, and anything built on
 * them) use population formulas by default and sample formulas after
 * setConfig(Config::Sample).
 *
 * Functions throw InsufficientData when the dataset is too small for the
 * calculation, and UndefinedResult when there are enough values but the
 * result has no defined value (for example, a mean of 0 in the coefficient of
 * variation).
 */
class Calculator
{
public:
	/**
	 * @brief Creates a calculator with an empty dataset.
	 *
	 * @pre   None
	 * @post  The dataset is empty and the configuration is Population.
	 */
	Calculator();

	/**
	 * @brief Sets whether calculations use population or sample formulas.
	 *
	 * @param new_config  The configuration to use from now on.
	 *
	 * @pre   None
	 * @post  The configuration is new_config.
	 */
	void setConfig(Config new_config);

	/**
	 * @brief   Gets the current configuration.
	 *
	 * @return  Population or Sample.
	 *
	 * @pre     None
	 */
	Config getConfig() const;

	/**
	 * @brief Inserts a value into the dataset at its sorted position.
	 *
	 * @param val  The value to insert. Duplicates are kept.
	 *
	 * @pre   None
	 * @post  The dataset contains val and its size has increased by 1.
	 */
	void insert(double val);

	/**
	 * @brief Inserts randomly generated values into the dataset.
	 *
	 * @param num_of_vals   The number of values to generate.
	 * @param lower_bound   The smallest value that can be generated.
	 * @param higher_bound  The largest value that can be generated.
	 * @return  A dataset holding only the values that were generated.
	 *
	 * @pre   num_of_vals is positive and lower_bound <= higher_bound.
	 * @post  The dataset contains num_of_vals new values within the bounds.
	 */
	Dataset insertRandom(int num_of_vals, double lower_bound, double higher_bound);

	/**
	 * @brief   Gets the smallest value.
	 *
	 * @return  The smallest value in the dataset.
	 *
	 * @pre     The dataset has at least 1 element.
	 * @throws  InsufficientData if the dataset is empty.
	 */
	double min() const;

	/**
	 * @brief Gets the largest value.
	 *
	 * @return  The largest value in the dataset.
	 *
	 * @pre     The dataset has at least 1 element.
	 * @throws  InsufficientData if the dataset is empty.
	 */
	double max() const;

	/**
	 * @brief Gets the range, the largest value minus the smallest.
	 *
	 * @return  max() - min().
	 *
	 * @pre     The dataset has at least 1 element.
	 * @throws  InsufficientData if the dataset is empty.
	 */
	double range() const;

	/**
	 * @brief   Gets the number of values in the dataset.
	 *
	 * @return  The number of elements, counting duplicates.
	 *
	 * @pre     None
	 */
	int size() const;

	/**
	 * @brief   Adds up all of the values.
	 *
	 * @return  The sum of the dataset, or 0 if it is empty.
	 *
	 * @pre     None
	 */
	double sum() const;

	/**
	 * @brief   Calculates the mean (average).
	 *
	 * @return  The sum divided by the size.
	 *
	 * @pre     The dataset has at least 1 element.
	 * @throws  InsufficientData if the dataset is empty.
	 */
	double mean() const;

	/**
	 * @brief   Calculates the median.
	 *
	 * @return  The middle value, or the average of the two middle values when the size is even.
	 *
	 * @pre     The dataset has at least 1 element.
	 * @throws  InsufficientData if the dataset is empty.
	 */
	double median() const;

	/**
	 * @brief   Finds the most frequently occurring value or values.
	 *
	 * @return  A dataset of every value that ties for the highest frequency, in
	 *          ascending order. If every value is unique, all of them are
	 *          returned. If the dataset is empty, the result is empty.
	 *
	 * @pre     None
	 */
	Dataset modes() const;

	/**
	 * @brief   Calculates the variance. Population divides the sum of squared differences by n, and sample divides by n - 1.
	 *
	 * @return  The variance.
	 *
	 * @pre     Population needs at least 1 element, sample needs at least 2.
	 * @throws  InsufficientData if there are too few elements.
	 */
	double variance() const;

	/**
	 * @brief   Calculates the standard deviation, the square root of the variance.
	 *
	 * @return  The standard deviation.
	 *
	 * @pre     Population needs at least 1 element, sample needs at least 2.
	 * @throws  InsufficientData if there are too few elements.
	 */
	double standard_deviation() const;

	/**
	 * @brief   Calculates the midrange, the average of the smallest and largest values.
	 *
	 * @return  The midrange
	 *
	 * @pre     The dataset has at least 1 element.
	 * @throws  InsufficientData if the dataset is empty.
	 */
	double midrange() const;

	/**
	 * @brief   Calculates the first and third quartiles.
	 *          Q1 is the median of the lower half and Q3 is the median of the upper
	 *          half. The median itself is excluded from both halves when the size is odd.
	 *
	 * @return  A dataset where [0] is Q1 and [1] is Q3.
	 *
	 * @pre     The dataset has at least 3 elements.
	 * @throws  InsufficientData if there are fewer than 3 elements.
	 */
	Dataset quartiles() const;

	/**
	 * @brief   Calculates the interquartile range.
	 *
	 * @return  Q3 - Q1.
	 *
	 * @pre     The dataset has at least 3 elements.
	 * @throws  InsufficientData if there are fewer than 3 elements.
	 */
	double interquartile_range() const;

	/**
	 * @brief   Finds outliers using the 1.5 * IQR rule.
	 *			A value is an outlier if it is below Q1 - 1.5 * IQR or above Q3 + 1.5 * IQR.
	 *			Values exactly on a fence are not outliers.
	 *
	 * @return  The outlying values, each listed once. Empty if there are none.
	 *
	 * @pre     The dataset has at least 3 elements.
	 * @throws  InsufficientData if there are fewer than 3 elements.
	 */
	std::set<double> outliers() const;

	/**
	 * @brief   Calculates the sum of squared differences from the mean.
	 *
	 * @return  The sum over all values of (value - mean)^2.
	 *
	 * @pre     The dataset has at least 1 element.
	 * @throws  InsufficientData if the dataset is empty.
	 */
	double sum_of_squared_differences() const;

	/**
	 * @brief   Calculates the mean absolute deviation.
	 *			The sum of |value - mean| divided by n. The result is the same for
	 *			population and sample configurations.
	 *
	 * @return  The mean absolute deviation.
	 *
	 * @pre     The dataset has at least 1 element.
	 * @throws  InsufficientData if the dataset is empty.
	 */
	double mean_absolute_deviation() const;

	/**
	 * @brief   Calculates the root mean square.
	 *
	 * @return  The square root of the mean of the squared values.
	 *
	 * @pre     The dataset has at least 1 element.
	 * @throws  InsufficientData if the dataset is empty.
	 */
	double root_mean_square() const;

	/**
	 * @brief   Calculates the standard error of the mean.
	 *
	 * @return  The standard deviation divided by the square root of n.
	 *
	 * @pre     Population needs at least 1 element, sample needs at least 2.
	 * @throws  InsufficientData if there are too few elements.
	 */
	double standard_error_mean() const;

	/**
	 * @brief   Calculates the skewness, a measure of how lopsided the distribution is.
	 *			Positive means a longer right tail and negative means a longer left tail.
	 *
	 * @return  The population or sample skewness, depending on the configuration.
	 *
	 * @pre     Population needs at least 1 element, sample needs at least 3.
	 * @throws  InsufficientData if there are too few elements.
	 * @throws  UndefinedResult if the standard deviation is 0 (all values identical).
	 */
	double skewness() const;

	/**
	 * @brief   Calculates the kurtosis, a measure of how heavy the distribution's tails are.
	 *			A normal distribution has a population kurtosis of 3.
	 *
	 * @return  The population or sample kurtosis, depending on the configuration.
	 *
	 * @pre     Population needs at least 1 element, sample needs at least 4.
	 * @throws  InsufficientData if there are too few elements.
	 * @throws  UndefinedResult if the standard deviation is 0 (all values identical).
	 */
	double kurtosis() const;

	/**
	 * @brief   Calculates the excess kurtosis, the kurtosis relative to a normal distribution.
	 *			Population is kurtosis() - 3. The sample version matches KURT in Excel and Google Sheets.
	 *
	 * @return  The population or sample excess kurtosis, depending on the configuration.
	 *
	 * @pre     Population needs at least 1 element, sample needs at least 4.
	 * @throws  InsufficientData if there are too few elements.
	 * @throws  UndefinedResult if the standard deviation is 0 (all values identical).
	 */
	double kurtosis_excess() const;

	/**
	 * @brief   Calculates the coefficient of variation.
	 *
	 * @return  The standard deviation divided by the mean. Negative if the mean is negative.
	 *
	 * @pre     Population needs at least 1 element, sample needs at least 2.
	 * @throws  InsufficientData if there are too few elements.
	 * @throws  UndefinedResult if the mean is 0.
	 */
	double coefficient_of_variation() const;

	/**
	 * @brief   Calculates the relative standard deviation as a percentage.
	 *
	 * @return  100 times the coefficient of variation.
	 *
	 * @pre     Population needs at least 1 element, sample needs at least 2.
	 * @throws  InsufficientData if there are too few elements.
	 * @throws  UndefinedResult if the mean is 0.
	 */
	double relative_standard_deviation() const;

	/**
	 * @brief   Builds a frequency table of the dataset.
	 *
	 * @return  A map from each distinct value to the number of times it occurs,
	 *          ordered by value. Empty if the dataset is empty.
	 *
	 * @pre   None
	 */
	std::map<double, int> frequencies() const;

private:
	/**
	 * @brief   Verifies that the dataset is large enough for a calculation.
	 *
	 * @param n The minimum number of elements required.
	 *
	 * @pre     n is a positive integer.
	 * @throws  InsufficientData(n) if the dataset has fewer than n elements.
	 */
	void require_at_least(int n) const;

	/**
	 * @brief Finds one of the quartiles.
	 *
	 * @param q_index  Which quartile to find: One for Q1, Two for the median, Three for Q3.
	 * @return  The value of that quartile.
	 *
	 * @pre     The median needs at least 1 element. Q1 and Q3 need at least 3.
	 * @throws  InsufficientData if there are too few elements.
	 */
	double find_quartile(QuartileIndex q_index) const;

	/**
	 * @brief Checks whether the dataset has an even number of elements.
	 *
	 * @return  true if the size is even, false if it is odd.
	 *
	 * @pre   None
	 */
	bool is_even() const;

private:
	Dataset data;                                ///< The values, kept in sorted order
	Config calc_config = Config::Population;     ///< Population or sample formulas
};