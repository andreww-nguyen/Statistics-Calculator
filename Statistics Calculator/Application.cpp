#include "Application.h"

#include <iostream>

Application::Application()
	: app_state { AppState::START }
{}

void Application::run()
{
	do
	{
		std::system("cls");
		switch (app_state)
		{
			case AppState::START: // starts the app
			{
				app_state = AppState::RUNNING;
				break;
			}

			case AppState::RUNNING: // displasy the main menu
			{
				std::cout << "\n\t"
			}

			case AppState::INSERTING: // displays teh inserting menu

			case AppState::DELETING: // displays the deleting menu

			case AppState::CALCULATING: // calls the proper operation

			case AppState::EXIT: return;
		}
		std::system("pause");
	} while (true);
}
