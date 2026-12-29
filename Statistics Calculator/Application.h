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

enum class CalculatorOption
{
	MIN = 'A',
	MAX,
	RANGE,
	SIZE,
	SUM,
	MEAN,
	MEDIAN,
	MODE,
	STANDARD_DEVIATION,
	VARIANCE,
	MIDRANGE,
	QUARTILES,
	INTERQUARTILE_RANGE,
	OUTLIERS,
	SUM_OF_SQUARES,
	MEAN_ABSOLUTE_DEVIATION,
	ROOT_MEAN_SQUARE,
	STANDARD_ERROR,
	SKEWNESS,
	KURTOSIS,
	KURTOSIS_EXCESS,
	COEFF_OF_VARIATION,
	RELATIVE_STANDARD_DEVIATION,
	FREQUENCY_TABLE,
	ALL_RESULTS,
	TEXT_ALL_RESULTS
};

class Application
{
public:
	Application();

	void run();

private:
	Calculator calc;
	AppState app_state { AppState::START };
	CalculatorOption calc_option { CalculatorOption::MIN };
};

