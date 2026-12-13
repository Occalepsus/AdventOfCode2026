#pragma once

#include "DayInterface.h"

class Day11 : public DayInterface
{
public:
	struct Instruction
	{
		int64_t value{ 0 };

		int64_t comparisonValue{ 0 };

		bool isAccNegative{ false };

		bool isConditional{ false };

		bool conditionIsAccGreaterThan{ false };

		bool doesSatisfyCondition(int64_t acc) const
		{
			if (!isConditional)
			{
				return true;
			}
			if (conditionIsAccGreaterThan)
			{
				return acc > comparisonValue;
			}
			else
			{
				return acc < comparisonValue;
			}
		}
	};

	Day11();

	~Day11() override = default;

	void commonInit() override;

	size_t part1() override;

	size_t part2() override;

private:
	static bool registered;

	std::vector<Instruction> instructions;
};
