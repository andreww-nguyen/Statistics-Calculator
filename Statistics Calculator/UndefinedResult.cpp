#include "UndefinedResult.h"

std::string UndefinedResult::get_message() const
{
	std::stringstream s;
	s << "Undefined Result (division by 0).";
	return s.str();
}