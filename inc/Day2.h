#pragma once

#include "DayInterface.h"

#include <unordered_map>

class Day2 : public DayInterface
{
public:
	Day2();

	~Day2() override = default;

	size_t part1() override;

	size_t part2() override;

private:
	static bool registered;

	static const std::unordered_map<char, int> charToPosition;
};
