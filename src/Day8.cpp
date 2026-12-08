#include "Day8.h"

#include "DayFactory.h"

#include <sstream>
#include <iostream>
#include <algorithm>

bool Day8::registered = []() {
	DayFactory::get().registerDay(8, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day8>();
		});
	return true;
}();

Day8::Day8()
	: DayInterface(8)
{}

size_t Day8::part1()
{
	size_t res{ 0 };

	size_t position{ std::stoull(inputLines[1].substr(std::string("Password start: ").length())) - 1 };
	size_t length{ std::stoull(inputLines[2].substr(std::string("Password length: ").length())) };

	std::ostringstream generatedString;
	generatedString << inputLines[0].substr(std::string("Seed: ").length());

	size_t count{ 0 };
	while (generatedString.view().size() < position + length)
	{
		std::string current{ generatedString.view().substr(count, count + 1) };
		std::ranges::reverse(current.begin(), current.end());
		generatedString << current;
		++count;
	}

	std::cout << "Complete: " << generatedString.view() << "\n";
	std::cout << "Generated string: " << generatedString.view().substr(position, length) << "\n";
	return res;
}

size_t Day8::part2()
{
	size_t res{ 0 };

	return res;
}

