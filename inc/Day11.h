#pragma once

#include "DayInterface.h"

class Day11 : public DayInterface
{
public:
	struct Range
	{
		int64_t min{ 0 };
		int64_t max{ 0 };

		// Returns true if the value is contained in the range, false otherwise
		bool contains(int64_t value) const
		{
			return value >= min && value <= max;
		}

		// Splits the range into two ranges
		// NOTE: This function considers the splitter to be in the range
		inline void split(int64_t splitter, Range& leftRange, Range& rightRange, bool leftIncludeSplitter = false) const
		{
			if (leftIncludeSplitter)
			{
				leftRange = { min, splitter };
				rightRange = { splitter + 1, max };
			}
			else
			{
				leftRange = { min, splitter - 1 };
				rightRange = { splitter, max };
			}
		}

		inline Range opposite() const
		{
			Range result{ -max, -min };
			return result;
		}

		// This displace the range by the given value, returning a new range
		// To take account of the integer overflow, the value is clamp
		inline friend Range operator+(const Range& range, int64_t value)
		{
			if (value > 0)
			{
				return { range.min + value, range.max > std::numeric_limits<int64_t>::max() - value ? std::numeric_limits<int64_t>::max() : range.max + value };
			}
			else
			{
				return { range.min < std::numeric_limits<int64_t>::min() - value ? std::numeric_limits<int64_t>::min() : range.min + value, range.max + value };
			}
		}

		inline friend Range operator-(const Range& range, int64_t value)
		{
			return range + (-value);
		}

		inline friend bool operator<(const Range& lhs, const Range& rhs)
		{
			return lhs.min < rhs.min;
		}

		inline bool isValid() const
		{
			return min <= max;
		}
	};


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
