#include "Exception.h"

std::string Exception::Message() const
{
	std::stringstream s;
	s << "\n\tERROR: " << this->get_message();

	return s.str();
}