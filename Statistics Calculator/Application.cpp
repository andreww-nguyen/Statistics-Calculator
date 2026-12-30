#include "Application.h"

#include "Input.h"
#include "Dataset.h"

#include <iostream>
#include <iomanip>
#include <map>
#include <set>

Application::Application()
	: app_state { AppState::START }, calc_option{ CalculatorOption::INVALID }
{}

void Application::run()
{
	do
	{
		switch (app_state)
		{
			case AppState::START: // starts the app
			{
				app_state = AppState::RUNNING;
				break;
			}

			case AppState::RUNNING: // displays the main menu
			{
				char option = displayMainMenu();
				switch (option)
				{
					case '0': app_state = AppState::EXIT; break;
					case '1': app_state = AppState::CONFIGURING; break;
					case '2': app_state = AppState::INSERTING; break;
					case '3': app_state = AppState::DELETING; break;
					default: // calculating option
					{
						if (option >= 'A' && option <= 'Z')
							calc_option = static_cast<CalculatorOption>(option);
						else
							calc_option = CalculatorOption::INVALID;

						app_state = AppState::CALCULATING;
					}
				}

				break;
			}

			case AppState::CONFIGURING: // change configuration to population or sample
			{
				std::cout << "inside configuring now";

				// change back to main menu/ running state
				app_state = AppState::RUNNING;

				std::system("pause");
				break;
			}

			case AppState::INSERTING: // displays the inserting menu
			{
				std::cout << "inside inserting now";

				// change back to main menu/ running state
				app_state = AppState::RUNNING;

				std::system("pause");
				break;
			}

			case AppState::DELETING: // displays the deleting menu
			{
				std::cout << "inside deleting now";

				// change back to main menu/ running state
				app_state = AppState::RUNNING;

				std::system("pause");
				break;
			}

			case AppState::CALCULATING: // calls the proper operation
			{
				calculate();

				// change back to main menu/ running state
				app_state = AppState::RUNNING;

				std::cout << "\n\n";
				std::system("pause");
				break;
			}

			case AppState::EXIT: return;
		}
	} while (true);
}

char Application::displayMainMenu() const
{
	std::system("cls");
	std::cout << "\n\tDescriptive Statistics Calculator Main Menu";
	std::cout << "\n\t" << std::string(110, 205);
	std::cout << "\n\t0. Exit";
	std::cout << "\n\t1. Configure Dataset to Sample or Population";
	std::cout << "\n\t2. Insert sort value(s) to the Dataset";
	std::cout << "\n\t3. Delete value(s) from the Dataset";
	std::cout << "\n\t" << std::string(110, 196);
	std::cout << "\n\tA. Find Minimum                   N. Find Outliers";
	std::cout << "\n\tB. Find Maximum                   O. Find Sum of Squares";
	std::cout << "\n\tC. Find Range                     P. Find Mean Absolute Deviation";
	std::cout << "\n\tD. Find Size                      Q. Find Root Mean Square";
	std::cout << "\n\tE. Find Sum                       R. Find Standard Error of Mean";
	std::cout << "\n\tF. Find Mean                      S. Find Skewness";
	std::cout << "\n\tG. Find Median                    T. Find Kurtosis";
	std::cout << "\n\tH. Find Mode(s)                   U. Find Kurtosis Excess";
	std::cout << "\n\tI. Find Standard Deviation        V. Find Coefficient of Variation";
	std::cout << "\n\tJ. Find Variance                  W. Find Relative Standard Deviation";
	std::cout << "\n\tK. Find Midrange                  X. Display Frequency Table";
	std::cout << "\n\tL. Find Quartiles                 Y. Display ALL statistical results";
	std::cout << "\n\tM. Find Interquartile Range       Z. Output ALL statistical results to text file";
	std::cout << "\n\t" << std::string(110, 205);

	// retrieve the user's input
	char option = std::toupper(Input::inputChar("\n\tOption: "));
	return option;
}

void Application::calculate() const
{
	try
	{
		switch (calc_option)
		{
			case CalculatorOption::INVALID:
			{
				std::cout << "\n\tERROR: Invalid calculator option.";
				break;
			}

			case CalculatorOption::MIN:
			{
				double min = calc.min();
				std::cout << "\n\tMinimum: " << min;
				break;
			}
				
			case CalculatorOption::MAX:
			{
				double max = calc.max();
				std::cout << "\n\tMaximum: " << max;
				break;
			}

			case CalculatorOption::RANGE:
			{
				double range = calc.range();
				std::cout << "\n\tRange: " << range;
				break;
			}

			case CalculatorOption::SIZE:
			{
				int size = calc.size();
				std::cout << "\n\tSize: " << size;
				break;
			}

			case CalculatorOption::SUM:
			{
				double sum = calc.sum();
				std::cout << "\n\tSum: " << sum;
				break;
			}

			case CalculatorOption::MEAN:
			{
				double mean = calc.mean();
				std::cout << "\n\tMean: " << mean;
				break;
			}

			case CalculatorOption::MEDIAN:
			{
				double median = calc.median();
				std::cout << "\n\tMedian: " << median;
				break;
			}

			case CalculatorOption::MODE:
			{
				auto mode = calc.modes();
				std::cout << "\n\tMode(s): " << mode;
				break;
			}

			case CalculatorOption::STANDARD_DEVIATION:
			{
				double standard_deviation = calc.standard_deviation();
				std::cout << "\n\tStandard deviation: " << standard_deviation;
				break;
			}

			case CalculatorOption::VARIANCE:
			{
				double variance = calc.variance();
				std::cout << "\n\tVariance: " << variance;
				break;
			}

			case CalculatorOption::MIDRANGE:
			{
				double midrange = calc.midrange();
				std::cout << "\n\tMidrange: " << midrange;
				break;
			}

			case CalculatorOption::QUARTILES:
			{
				Dataset quartiles = calc.quartiles();
				std::cout << "\n\tQ1: " << quartiles[0];
				std::cout << "\n\tQ2: " << quartiles[1];
				break;
			}

			case CalculatorOption::INTERQUARTILE_RANGE:
			{
				double IQR = calc.interquartile_range();
				std::cout << "\n\tInterquartile range: " << IQR;
				break;
			}

			case CalculatorOption::OUTLIERS:
			{
				std::set<double> outliers = calc.outliers();
				std::cout << "\n\tOutliers: ";

				for (double value : outliers)
					std::cout << value << " ";

				break;
			}

			case CalculatorOption::SUM_OF_SQUARES:
			{
				double sum_of_squares = calc.sum_of_squared_differences();
				std::cout << "\n\tSum of squared differences: " << sum_of_squares;
				break;
			}

			case CalculatorOption::MEAN_ABSOLUTE_DEVIATION:
			{
				double mad = calc.mean_absolute_deviation();
				std::cout << "\n\tMean absolute deviation: " << mad;
				break;
			}

			case CalculatorOption::ROOT_MEAN_SQUARE:
			{
				double rms = calc.root_mean_square();
				std::cout << "\n\tRoot mean square: " << rms;
				break;
			}

			case CalculatorOption::STANDARD_ERROR:
			{
				double standard_error = calc.standard_error_mean();
				std::cout << "\n\tStandard error: " << standard_error;
				break;
			}

			case CalculatorOption::SKEWNESS:
			{
				double skewness = calc.skewness();
				std::cout << "\n\tSkewness: " << skewness;
				break;
			}

			case CalculatorOption::KURTOSIS:
			{
				double kurtosis = calc.kurtosis();
				std::cout << "\n\tKurtosis: " << kurtosis;
				break;
			}

			case CalculatorOption::KURTOSIS_EXCESS:
			{
				double kurtosis_excess = calc.kurtosis_excess();
				std::cout << "\n\tKurtosis excess: " << kurtosis_excess;
				break;
			}

			case CalculatorOption::COEFF_OF_VARIATION:
			{
				double coefficient_of_variation = calc.coefficient_of_variation();
				std::cout << "\n\tCoefficient of variation: " << coefficient_of_variation;
				break;
			}

			case CalculatorOption::RELATIVE_STANDARD_DEVIATION:
			{
				double relative_standard_deviation = calc.relative_standard_deviation();
				std::cout << "\n\tRelative standard deviation: " << relative_standard_deviation;
				break;
			}

			case CalculatorOption::FREQUENCY_TABLE:
			{
				std::map<double, int> frequencies = calc.frequencies();
				std::cout << "\n\t" << std::setw(7) << "Val" << std::setw(7) << "Freq" << std::setw(12) << "Freq(%)" ;

				for (const auto &[value, freq] : frequencies)
					std::cout << "\n\t" << std::setw(7) << value << std::setw(7) << freq 
					<< std::setw(10) << (freq / static_cast<double>(calc.size())) * 100 << "%";

				break;
			}

			case CalculatorOption::ALL_RESULTS:
				break;

			case CalculatorOption::TEXT_ALL_RESULTS:
				break;
		}
	}
	catch (const Exception &e)
	{
		std::cout << e.Message();
	}
}