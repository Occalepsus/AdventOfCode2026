#include "Day4.h"

#include "DayFactory.h"

#include <iostream>
#include <sstream>

namespace
{
	size_t getRecurringPattern(const std::string_view& line)
	{
		std::string pattern{};
		for (;;)
		{
			// Reset pattern including the next character in the line
			pattern = line.substr(0, pattern.size() + 1);

			bool sequenceValid{ true };
			
			for (size_t sequenceStart{ pattern.size() }; sequenceStart < line.size() && sequenceValid; sequenceStart += pattern.size())
			{
				for (size_t sequenceCount{ 0 }; sequenceCount < pattern.size() && sequenceStart + sequenceCount < line.size(); ++sequenceCount)
				{
					char& patternChar{ pattern[sequenceCount] };
					char currentChar{ line[sequenceStart + sequenceCount] };

					// Assign the pattern char if it is a '?'
					if (patternChar == '?')
					{
						patternChar = currentChar;
					}

					// Seq is valid if sequence char is a '?', or if they are equal
					if (currentChar != '?' && currentChar != patternChar)
					{
						sequenceValid = false;
						break;
					}
				}
			}

			if (sequenceValid)
			{
				return pattern.size();
			}
		}
	}
}

bool Day4::registered = []() {
	DayFactory::get().registerDay(4, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day4>();
		});
	return true;
}();

Day4::Day4()
	: DayInterface(4)
{}

size_t Day4::part1()
{
	size_t res{ 0 };

	for (const std::string& inputLine : inputLines)
	{
		res += getRecurringPattern(inputLine);
		std::cout << res << std::endl;
	}

	return res;
}

size_t Day4::part2()
{

	std::ostringstream oss{};
	for (const std::string& inputLine : inputLines)
	{
		oss << inputLine;
	}
	std::string line{ oss.str() };

	return getRecurringPattern(line);
}
