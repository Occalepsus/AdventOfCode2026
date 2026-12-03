#include "Day2.h"

#include "DayFactory.h"

#include <iostream>

bool Day2::registered = []() {
	DayFactory::get().registerDay(2, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day2>();
		});
	return true;
}();

const std::unordered_map<char, int> Day2::charToPosition
{
	{ 'r', 0 },
	{ 'o', 1 },
	{ 'y', 2 },
	{ 'g', 3 },
	{ 'b', 4 },
	{ 'v', 5 }
};

Day2::Day2()
	: DayInterface(2)
{}

size_t Day2::part1()
{
	size_t res{ 0 };

	std::string program{ 'r' + inputLines[0]};
	
	auto itFrom{ program.begin() };
	auto itTo{ program.begin() + 1 };

	while (itTo != program.end())
	{
		if (*itFrom == *itTo)
		{
			res += charToPosition.size();
		}
		else
		{
			res += Utilities::positiveModulo(static_cast<size_t>(charToPosition.at(*itTo) - charToPosition.at(*itFrom) + static_cast<int>(charToPosition.size())), charToPosition.size());
		}                                                                                                                                               

		itFrom++;
		itTo++;
	}

	return res;
}

size_t Day2::part2()
{
	size_t res{ 0 };

	std::unordered_map<char, size_t> colorCount{};

	for (char c : inputLines[0])
	{
		++colorCount[c];
	}

	char currentColor{ 'r' };
	++colorCount['r'];

	while (!colorCount.empty())
	{
		res += (colorCount[currentColor] - 1) * 6;

		colorCount.erase(currentColor);

		char nextColor{ currentColor };
		size_t furthestDistance{ 0 };
		for (auto const& [color, _] : colorCount)
		{
			size_t distance{ Utilities::positiveModulo(static_cast<size_t>(charToPosition.at(color) - charToPosition.at(currentColor) + static_cast<int>(charToPosition.size())), charToPosition.size()) };
			if (distance > furthestDistance)
			{
				furthestDistance = distance;
				nextColor = color;
			}
		}

		if (currentColor != nextColor)
		{
			res += furthestDistance;
		}

		currentColor = nextColor;
	}

	return res;
}
