#include "OutOfBounds.h"

OutOfBounds::OutOfBounds(int index)
	: index{index}
{}

std::string OutOfBounds::get_message() const
{
	std::stringstream s;
	s << "Index: [" << index << "] is out of bounds\n";
	return s.str();
}