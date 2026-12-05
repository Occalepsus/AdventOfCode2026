#include "Day5.h"

#include "DayFactory.h"

#include <unordered_set>
#include <numeric>
#include <queue>

struct Microwave
{
	int displayedValue{ 0 };

	void trySetValue(int value)
	{
		// Only set the value if it's different from the current value and within the valid range (0 to 9999)
		if (value != displayedValue && value >= 0 && value <= 9999)
		{
			displayedValue = value;
		}
	}

	// Append a character to the displayed value (from '0' to '9')
	void append(char value)
	{
		trySetValue(displayedValue * 10 + (value - '0'));
	}

	// Multiply the displayed value by a given value
	void multiply(int value)
	{
		trySetValue(displayedValue * value);
	}

	// Divide the displayed value by a given value
	void divide(int value)
	{
		trySetValue(displayedValue / value);
	}

	// Replace all occurrences of a digit in the displayed value with another digit
	// No need to use trySetValue here since the displayed value will always be within the valid range after replacement
	void replaceDigit(char oldDigit, char newDigit)
	{
		// Specific case: displayedValue is 0 and oldDigit is '0', we need to handle this case separately
		if (displayedValue == 0 && oldDigit == '0')
		{
			displayedValue = newDigit - '0';
			return;
		}

		int difference = newDigit - oldDigit;
		int multiplier = 1;

		int oldDigitValue = oldDigit - '0';
		int croppedValue = displayedValue;

		while (croppedValue > 0)
		{
			if (croppedValue % 10 == oldDigitValue)
			{
				displayedValue += difference * multiplier;
			}
			multiplier *= 10;
			croppedValue /= 10;
		}
	}

	// Convert the displayed value to octal representation
	void toOctal()
	{
		int toConvert = displayedValue;

		int asOctal = 0;
		int multiplier = 1;

		while (toConvert != 0)
		{
			asOctal = asOctal + (toConvert % 8) * multiplier;
			toConvert = toConvert / 8;
			multiplier = multiplier * 10;
		}

		trySetValue(asOctal);
	}

	// Remove the last digit from the displayed value (backspace)
	void backspace()
	{
		trySetValue(displayedValue / 10);
	}
};

bool Day5::registered = []() {
	DayFactory::get().registerDay(5, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day5>();
		});
	return true;
}();

Day5::Day5()
	: DayInterface(5)
{}

void Day5::commonInit()
{
	extractOperations(inputLines[0]);
}

size_t Day5::part1()
{
	std::unordered_set<int> results;

	for (auto firstOpIt{ operations.begin() }; firstOpIt != operations.end(); ++firstOpIt)
	{
		for (auto secondOpIt{ operations.begin() }; secondOpIt != operations.end(); ++secondOpIt)
		{
			for (auto thirdOpIt{ operations.begin() }; thirdOpIt != operations.end(); ++thirdOpIt)
			{
				Microwave microwave;
				firstOpIt->apply(microwave);
				secondOpIt->apply(microwave);
				thirdOpIt->apply(microwave);
				results.insert(microwave.displayedValue);
			}
		}
	}

	return std::accumulate(results.begin(), results.end(), static_cast<size_t>(0));
}

size_t Day5::part2()
{
	std::unordered_set<int> results;
	std::queue<int> resultsToCompute;
	resultsToCompute.push(0); // Start with the initial displayed value of 0

	while (!resultsToCompute.empty())
	{
		// Get the next value in the queue to compute
		int currentValue = resultsToCompute.front();
		resultsToCompute.pop();

		for (auto const& operation : operations)
		{
			// Create a Microwave instance with the current displayed value
			Microwave microwaveCopy;
			microwaveCopy.displayedValue = currentValue;

			// Apply the operation to the microwave copy
			operation.apply(microwaveCopy);

			// If the result is new, add it to the results set and queue it for further computation
			auto [iterator, isNewResult] { results.insert(microwaveCopy.displayedValue) };
			if (isNewResult)
			{
				resultsToCompute.push(microwaveCopy.displayedValue);
			}
		}
	}

	return std::accumulate(results.begin(), results.end(), static_cast<size_t>(0));
}

void Day5::extractOperations(std::string_view const& input)
{
	operations.clear();

	operations.emplace_back("nullOpt", [](Microwave& microwave) { /* Operation does nothing */ });

	for (size_t currentCharId{ 0 }; currentCharId != input.size(); ++currentCharId)
	{
		if (input[currentCharId] == '[')
		{
			switch (input[currentCharId + 1])
			{
			case '*':
				operations.emplace_back(
					std::format("*{}", input[currentCharId + 2]),
					[c = input[currentCharId + 2]](Microwave& microwave)
					{
						microwave.multiply(c - '0');
					}
				);
				break;
			case '/':
				operations.emplace_back(
					std::format("/{}", input[currentCharId + 2]),
					[c = input[currentCharId + 2]](Microwave& microwave)
					{
						microwave.divide(c - '0');
					}
				);
				break;
			case 'o':
				operations.emplace_back(
					"oct",
					[](Microwave& microwave)
					{
						microwave.toOctal();
					}
				);
				break;
			case 'b':
				operations.emplace_back(
					"bksp",
					[](Microwave& microwave)
					{
						microwave.backspace();
					}
				);
				break;
			default:
				if (input[currentCharId + 2] == '-')
				{
					operations.emplace_back(
						std::format("replace {}-{}", input[currentCharId + 1], input[currentCharId + 4]),
						[oldDigit = input[currentCharId + 1], newDigit = input[currentCharId + 4]](Microwave& microwave)
						{
							microwave.replaceDigit(oldDigit, newDigit);
						}
					);
				}
				else
				{
					operations.emplace_back(
						std::format("append {}", input[currentCharId + 1]),
						[c = input[currentCharId + 1]](Microwave& microwave)
						{
							microwave.append(c);
						}
					);
				}
				break;
			}
		}
	}
}
