#include "Day1.h"

#include "DayFactory.h"

#include <iostream>
#include <algorithm>

bool Day1::registered = []() {
	DayFactory::get().registerDay(1, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day1>();
		});
	return true;
}();

Day1::Day1()
	: DayInterface(1)
{
	getIdCount();
}

size_t Day1::part1()
{
	size_t res{ 1 };

	for (size_t i{ idCountVec.size() - 3 }; i < idCountVec.size(); ++i)
	{
		res *= std::stoull(idCountVec[i].first);
	}

	return res;
}

size_t Day1::part2()
{
	size_t res{ 1 };

	for (int i{ 0 }; i < 3; ++i)
	{
		res *= std::stoull(idCountVec[i].first);
	}

	return res;
}

void Day1::getIdCount()
{
	std::unordered_map<std::string, size_t> idCount;

	for (const std::string& line : inputLines)
	{
		idCount[line]++;
	}

	idCountVec.assign(idCount.begin(), idCount.end());
	std::ranges::sort(idCountVec, [](const auto& a, const auto& b) { return a.second < b.second; });
}
