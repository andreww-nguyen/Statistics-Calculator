#pragma once
#include "Exception.h"

class OutOfBounds : public Exception
{
public:
	OutOfBounds(int index);

private:
	std::string get_message() const override;

private:
	int index;
};

