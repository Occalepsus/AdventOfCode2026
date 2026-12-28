#include "Day11.h"

#include "DayFactory.h"

#include <iostream>
#include <regex>
#include <algorithm>
#include <numeric>

namespace
{
	const std::regex instructionRegex{ R"(acc = (acc|-?[0-9]+) [+-] (acc|-?[0-9]+)(?: if acc ([<>]) (-?[0-9]+))?)" };
}

bool Day11::registered = []() {
	DayFactory::get().registerDay(11, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day11>();
		});
	return true;
}();

Day11::Day11()
	: DayInterface(11)
{}

void Day11::commonInit()
{
	instructions.clear();

	for (const auto& line : inputLines)
	{
		std::match_results<std::string::const_iterator> matchResults;
		std::regex_match(line, matchResults, instructionRegex);

		if (matchResults.size() == 5)
		{
			instructions.emplace_back();
			Instruction& instruction = instructions.back();
			std::string lhs = matchResults.str(1);
			std::string rhs = matchResults.str(2);

			// The value to add to the accumulator is lhs or rhs, the other one of "acc"
			instruction.value = std::stoll(lhs == "acc" ? rhs : lhs);
			
			// The instruction negate acc if rhs is "acc"
			instruction.isAccNegative = rhs == "acc";

			// If the instruction is conditional, we have 5 match results, otherwise 3
			if (matchResults[3].matched)
			{
				instruction.isConditional = true;
				instruction.comparisonValue = std::stoll(matchResults.str(4));
				instruction.conditionIsAccGreaterThan = matchResults.str(3) == ">";
			}
		}
	}
}

size_t Day11::part1()
{
	int64_t acc{ 2026 };

	for (const auto& instruction : instructions)
	{
		if (instruction.doesSatisfyCondition(acc))
		{
			acc = instruction.isAccNegative ? instruction.value - acc : instruction.value + acc;
		}
	}

	std::cout << "Accumulator value after executing instructions: " << acc << std::endl;
	return acc;
}

size_t Day11::part2()
{
	std::vector<Range> possibleAccValues{ { 2026, 2026 } };
	std::vector<Range> newPossibleAccValues;

	int instructionCount{ 0 };
	for (auto instructionIt{ instructions.crbegin() }; instructionIt != instructions.crend(); ++instructionIt)
	{
		Instruction instruction = *instructionIt;

		newPossibleAccValues.clear();
		newPossibleAccValues.reserve(possibleAccValues.size() * 2); // There can be at most 2 new possible acc values for each previous acc value

		for (Range const& range : possibleAccValues)
		{
			// First, unapply the instruction to the range of possible acc values
			Range newRange = range - instruction.value;
			if (instruction.isAccNegative)
			{
				newRange = newRange.opposite();
			}

			// If the instruction is not conditional, we can just add the new range to the new possible acc values
			if (!instruction.isConditional)
			{
				newPossibleAccValues.push_back(newRange);
			}
			// Otherwise, we need to find which values satisfy the instruction (in the newRange) and which does not (in the old range)
			else
			{
				// Make the new range satisfy the condition by adjusting its min or max to be on the correct side of the comparison value
				// If it cannot, it will be an invalid range and will not be added to the new possible acc values
				if (instruction.conditionIsAccGreaterThan)
				{
					newRange.min = std::max(newRange.min, instruction.comparisonValue + 1);
				}
				else
				{
					newRange.max = std::min(newRange.max, instruction.comparisonValue - 1);
				}

				// Make the unmodified range not satisfy the condition by adjusting its min or max to be on the opposite side of the comparison value
				Range unmodifiedRange = range;
				if (instruction.conditionIsAccGreaterThan)
				{
					unmodifiedRange.max = std::min(unmodifiedRange.max, instruction.comparisonValue);
				}
				else
				{
					unmodifiedRange.min = std::max(unmodifiedRange.min, instruction.comparisonValue);
				}
				
				if (newRange.isValid())
				{
					newPossibleAccValues.push_back(newRange);
				}
				if (unmodifiedRange.isValid())
				{
					newPossibleAccValues.push_back(unmodifiedRange);
				}
			}
		}
		++instructionCount;

		// Now, merge overlapping ranges in newPossibleAccValues and place the result in possibleAccValues
		possibleAccValues.clear();
		possibleAccValues.reserve(newPossibleAccValues.size());

		// First, sort the ranges by their min value
		std::ranges::sort(newPossibleAccValues, [](const Range& a, const Range& b) { return a.min < b.min; });

		// Then, go through the sorted ranges and merge overlapping ones
		auto leftRangeIt{ newPossibleAccValues.begin() };
		auto rightRangeIt{ newPossibleAccValues.begin() + 1 };
		while (rightRangeIt != newPossibleAccValues.end())
		{
			// If the left range max is less than the right range min, then they do not overlap and we can add the left range to possibleAccValues
			if (leftRangeIt->max + 1 < rightRangeIt->min)
			{
				possibleAccValues.emplace_back(*leftRangeIt);
				leftRangeIt = rightRangeIt;
				++rightRangeIt;
			}
			// Else, extend the left range max to the right range max if it is greater (modifying it in-place), and move the right range iterator forward
			else
			{
				leftRangeIt->max = std::max(leftRangeIt->max, rightRangeIt->max);
				++rightRangeIt;
			}
		}

		// Add the last left range to possibleAccValues (it could not have been added in the loop if there were no more right ranges to compare to)
		possibleAccValues.emplace_back(*leftRangeIt);
	}

	return std::accumulate(possibleAccValues.begin(), possibleAccValues.end(), 0ULL, [](size_t sum, const Range& range) { return sum + (range.max - range.min + 1); });
}
