#pragma once
#include "Calculator.h"

enum class AppState
{
	RUNNING,
	CALCULATING,
	RESULT,
	EXIT
};

class Application
{

private:
	Calculator calc;
	AppState app_state { AppState::RUNNING };
};

