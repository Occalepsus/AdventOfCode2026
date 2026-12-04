#pragma once

#include "DayInterface.h"

class Day4 : public DayInterface
{
public:
	Day4();

	~Day4() override = default;

	size_t part1() override;

	size_t part2() override;

private:
	static bool registered;
};
