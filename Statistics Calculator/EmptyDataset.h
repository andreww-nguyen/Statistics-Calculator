#pragma once
#include "Exception.h"
class EmptyDataset : public Exception
{
private:
	std::string getMessage() const override;
};

