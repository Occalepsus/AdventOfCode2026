#include "Day7.h"

#include "DayFactory.h"

#include <iostream>

bool Day7::registered = []() {
	DayFactory::get().registerDay(7, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day7>();
		});
	return true;
}();

Day7::Day7()
	: DayInterface(7)
{}

void Day7::commonInit()
{
	const size_t symbolIsSize{ std::string(" is ").length() };
	const size_t symbolAtSize{ std::string("at ").length() };
	const size_t symbolBetweenSize{ std::string("between ").length() };
	const size_t symbolAndSize{ std::string(" and ").length() };
	const size_t symbolFromSize{ std::string(" from ").length() };

	keyPoints.clear();
	for (auto const& line : inputLines)
	{
		const size_t keyNameEndPos{ line.find(' ') };
		const size_t keyTypeChar{ keyNameEndPos + symbolIsSize };

		const std::string keyName{ line.substr(0, keyNameEndPos) };

		// Get or create the key point and set its name
		KeyPoint* keyPoint{ keyPoints.try_emplace(keyName, std::make_unique<KeyPoint>()).first->second.get() };
		keyPoint->pointName = keyName;

		switch (line[keyTypeChar])
		{
		case 'a': // "... is at ..."
		{
			const size_t separatorPos{ line.find(',', keyTypeChar + symbolAtSize) };
			keyPoint->position.x = std::stoi(line.substr(keyTypeChar + symbolAtSize, separatorPos - (keyTypeChar + symbolAtSize)));
			keyPoint->position.y = std::stoi(line.substr(separatorPos + 1));

			keyPoint->resolution = KeyPointResolution::Resolved;
			break;
		}
		case 'b': // "... is between ..."
		{
			const size_t firstKeyNameEndPos{ line.find(' ', keyTypeChar + symbolBetweenSize) };
			const std::string firstKeyName{ line.substr(keyTypeChar + symbolBetweenSize, firstKeyNameEndPos - (keyTypeChar + symbolBetweenSize)) };
			const std::string secondKeyName{ line.substr(firstKeyNameEndPos + symbolAndSize) };
			keyPoint->relativeToA = keyPoints.try_emplace(firstKeyName, std::make_unique<KeyPoint>()).first->second.get();
			keyPoint->relativeToB = keyPoints.try_emplace(secondKeyName, std::make_unique<KeyPoint>()).first->second.get();

			keyPoint->resolution = KeyPointResolution::BetweenOther;
			break;
		}
		case '+': // "... is + ... from ..."
		case '-': // "... is - ... from ..."
		{
			const size_t separatorPos{ line.find(',', keyTypeChar + 2) }; // + or - and at least one digit
			const size_t coordinatesEndPos{ line.find(' ', separatorPos) };
			keyPoint->relativeToPoint.x = std::stoi(line.substr(keyTypeChar, separatorPos - keyTypeChar));
			keyPoint->relativeToPoint.y = std::stoi(line.substr(separatorPos + 1, coordinatesEndPos - (separatorPos + 1)));

			keyPoint->relativeToA = keyPoints.try_emplace(line.substr(coordinatesEndPos + symbolFromSize), std::make_unique<KeyPoint>()).first->second.get();

			keyPoint->resolution = KeyPointResolution::RelativeToOther;
			break;
		}
		// Should not happen for valid input, but just in case
		default:
			keyPoint->resolution = KeyPointResolution::Unknown;
			break;
		}
	}
}

size_t Day7::part1()
{
	KeyPoint* shovelPoint{ keyPoints["SHOVEL"].get() };

	resolveKeyPoint(shovelPoint);

	std::cout << "SHOVEL position: (" << shovelPoint->position.x << "," << shovelPoint->position.y << ")\n";

	return 0;
}

size_t Day7::part2()
{
	KeyPoint* xPoint{ keyPoints["X"].get() };

	resolveKeyPoint(xPoint);

	std::cout << "X position: (" << xPoint->position.x << "," << xPoint->position.y << ")\n";

	return 0;
}

void Day7::resolveKeyPoint(KeyPoint* keyPoint)
{
	if (keyPoint->resolution == KeyPointResolution::RelativeToOther && keyPoint->relativeToA != nullptr)
	{
		resolveKeyPoint(keyPoint->relativeToA);
		keyPoint->position = keyPoint->relativeToA->position + keyPoint->relativeToPoint;
		keyPoint->resolution = KeyPointResolution::Resolved;
	}
	else if (keyPoint->resolution == KeyPointResolution::BetweenOther && keyPoint->relativeToA != nullptr && keyPoint->relativeToB != nullptr)
	{
		resolveKeyPoint(keyPoint->relativeToA);
		resolveKeyPoint(keyPoint->relativeToB);
		keyPoint->position = (keyPoint->relativeToA->position + keyPoint->relativeToB->position) / 2;
		keyPoint->resolution = KeyPointResolution::Resolved;
	}
}