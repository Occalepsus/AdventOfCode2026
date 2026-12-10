#include "Day8.h"

#include "DayFactory.h"

#include <sstream>
#include <iostream>
#include <algorithm>

namespace
{
	char generateCharAtIndex(const std::string_view& seed, int64_t index)
	{
		if (index < static_cast<int64_t>(seed.size()))
		{
			return seed[index];
		}

		// Goal: decompose index into size + s(p) + i, where s(p) is the sum of natural numbers from 1 to p, and i is the offset of the p-th generated character sequence.

		// First step: find the biggest p possible such as size + s(p) <= index
		// s(p) = p * (p + 1) / 2 => p * (p + 1) <= 2 * (index - size) => p^2 + p - 2 * (index - size) <= 0. We need to solve this quadratic equation and take the floor of the solution.
		const int64_t size{ static_cast<int64_t>(seed.size()) };
		const int64_t discriminant{ 1 + 8 * (index - size) };
		const int64_t p{ static_cast<int64_t>(std::floor((-1 + std::sqrt(discriminant)) / 2)) };

		// Second step: find the offset i of the p-th generated character sequence
		const int64_t s_p{ p * (p + 1) / 2 };
		const int64_t i{ index - size - s_p };

		// Third step: find the character at index 2 * p - i in the seed
		return generateCharAtIndex(seed, 2 * p - i);
	}
}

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

	std::cout << "Generated string: " << generatedString.view().substr(position, length) << "\n";
	return 0;
}

size_t Day8::part2()
{
	constexpr size_t positionOffset{ 100000000000000 };
	const size_t position{ std::stoull(inputLines[1].substr(std::string("Password start: ").length())) - 1 + positionOffset };
	const size_t length{ std::stoull(inputLines[2].substr(std::string("Password length: ").length())) };

	const std::string seed{ inputLines[0].substr(std::string("Seed: ").length()) };

	// Generate the string at position + positionOffset of length length char by char, by reverse-generating them
	std::string generatedStringPortion{};
	for (int i{ 0 }; i < length; ++i)
	{
		generatedStringPortion += generateCharAtIndex(seed, position + i);
	}

	std::cout << "Generated string portion: " << generatedStringPortion << "\n";

	return 0;
}
