#pragma once
#include "Exception.h"
class EmptyDataset : public Exception
{
private:
	std::string get_message() const override;
};

