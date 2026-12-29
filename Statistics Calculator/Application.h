#pragma once
#include "Calculator.h"

enum class AppState
{
	START,
	RUNNING,
	INSERTING,
	DELETING,
	CALCULATING,
	EXIT
};

class Application
{
public:
	Application();

	void run();

private:
	Calculator calc;
	AppState app_state { AppState::START };
};

