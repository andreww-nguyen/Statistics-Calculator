#include "EmptyDataset.h"

std::string EmptyDataset::getMessage() const
{
	std::stringstream s;
	s << "Dataset is empty\n";
	return s.str();
}