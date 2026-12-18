#pragma once
#include "Exception.h"
class InsufficientData : public Exception
{
public:
	InsufficientData(int n);

private:
	std::string get_message() const override;

private:
	int required_elements;
};

