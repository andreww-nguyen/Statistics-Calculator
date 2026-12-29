#include "Application.h"
#include "Input.h"

#include <iostream>

Application::Application()
	: app_state { AppState::START }, calc_option{ CalculatorOption::MIN }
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
				char option = Input::inputChar("\n\tOption: ");
				calc_option = static_cast<CalculatorOption>(option);

				// change the app state
				app_state = AppState::CALCULATING;
				break;
			}

			case AppState::INSERTING: // displays the inserting menu
			{
				
				break;
			}

			case AppState::DELETING: // displays the deleting menu
			{
				break;
			}

			case AppState::CALCULATING: // calls the proper operation
			{
				std::cout << "inside calculating now";

				// change back to main menu/ running state
				app_state = AppState::RUNNING;

				std::system("pause");
				break;
			}

			case AppState::EXIT: return;
		}
	} while (true);
}
