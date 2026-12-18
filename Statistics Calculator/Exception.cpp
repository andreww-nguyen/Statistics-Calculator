#include "Exception.h"

std::string Exception::Message() const
{
	std::stringstream s;
	s << "ERROR: " << this->get_message();

	return s.str();
}