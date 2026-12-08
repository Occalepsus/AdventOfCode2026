#pragma once

#include "DayInterface.h"

class Day8 : public DayInterface
{
public:
	Day8();

	~Day8() override = default;

	size_t part1() override;

	size_t part2() override;

private:
	static bool registered;
};
