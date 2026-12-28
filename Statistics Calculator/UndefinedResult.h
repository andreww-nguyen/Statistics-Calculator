#pragma once
#include "Exception.h"
class UndefinedResult : public Exception
{
	std::string get_message() const;
};

