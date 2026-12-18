#include "EmptyDataset.h"

std::string EmptyDataset::get_message() const
{
	std::stringstream s;
	s << "Dataset is empty\n";
	return s.str();
}