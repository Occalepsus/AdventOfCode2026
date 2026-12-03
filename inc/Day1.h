#pragma once

#include "DayInterface.h"

class Day1 : public DayInterface
{
public:
	Day1();

	~Day1() override = default;

	size_t part1() override;

	size_t part2() override;

private:
	static bool registered;

	std::vector<std::pair<std::string, size_t>> idCountVec;

	void getIdCount();
};
