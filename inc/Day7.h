#pragma once

#include "DayInterface.h"

#include <unordered_map>

class Day7 : public DayInterface
{
public:

	enum class KeyPointResolution
	{
		Resolved = 0,
		BetweenOther,
		RelativeToOther,
		Unknown
	};

	struct KeyPoint
	{
		std::string pointName{ "" };

		Vector2D<int> position{ 0, 0 };
	
		KeyPointResolution resolution{ KeyPointResolution::Unknown };

		KeyPoint* relativeToA{ nullptr };
		KeyPoint* relativeToB{ nullptr };

		Vector2D<int> relativeToPoint{ 0, 0 };
	};

	Day7();

	~Day7() override = default;

	void commonInit() override;

	size_t part1() override;

	size_t part2() override;

private:
	static bool registered;

	std::unordered_map<std::string, std::unique_ptr<KeyPoint>> keyPoints;

	void resolveKeyPoint(KeyPoint* keyPoint);
};
