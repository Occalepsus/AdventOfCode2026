#include "Day11.h"

#include "DayFactory.h"

#include <iostream>
#include <regex>
#include <unordered_set>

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
	std::vector<int64_t> possibleAccValues{ 2026 };
	std::vector<int64_t> newPossibleAccValues;

	int instructionCount{ 0 };
	for (auto instructionIt{ instructions.crbegin() }; instructionIt != instructions.crend(); ++instructionIt)
	{
		Instruction instruction = *instructionIt;

		newPossibleAccValues.clear();
		newPossibleAccValues.reserve(possibleAccValues.size() * 2); // There can be at most 2 new possible acc values for each previous acc value

		for (const auto& acc : possibleAccValues)
		{
			// If acc does not satisfy the condition, then it is not modified, insert it in the new set of possible acc values
			if (!instruction.doesSatisfyCondition(acc))
			{
				newPossibleAccValues.push_back(acc);
			}

			// Get the previous acc value that would have led to the current acc value after executing the instruction
			// acc = +/-newAcc + value <=> newAcc = +/-(acc - value)
			int64_t newAcc = (acc - instruction.value) * (instruction.isAccNegative ? -1 : 1);

			// If the new acc value satisfies the condition, insert it in the new set of possible acc values. Otherwise it could not have led to the current acc value after executing the instruction
			if (instruction.doesSatisfyCondition(newAcc))
			{
				newPossibleAccValues.push_back(newAcc);
			}
		}
		++instructionCount;

		possibleAccValues.swap(newPossibleAccValues);
	}

	// Remove duplicates from the possible acc values
	std::unordered_set<int64_t> uniquePossibleAccValues(possibleAccValues.begin(), possibleAccValues.end());

	std::cout << "Possible accumulator values before executing instructions: ";
	for (const auto& acc : uniquePossibleAccValues)
	{
		std::cout << acc << ", ";
	}

	return uniquePossibleAccValues.size();
}
