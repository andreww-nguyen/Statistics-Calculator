#include "InsufficientData.h"
InsufficientData::InsufficientData(int n)
	: required_elements { n }
{}

std::string InsufficientData::get_message() const
{
	std::stringstream s;
	s << "Insufficient data in the dataset (req. " << required_elements << "+\n";
	return s.str();
}
