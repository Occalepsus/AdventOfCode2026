#pragma once

#include "DayInterface.h"

#include <array>

class Day9 : public DayInterface
{
public:
	enum class Connection : uint8_t
	{
		unknown = 0,
		blocked,
		connected
	};

	enum class Direction : uint8_t
	{
		left = 0,
		right,
		top,
		bottom
	};

	// Connections in the order of { left, right, top, bottom }
	using TileConnections = std::array<Connection, 4>;

	Day9();

	~Day9() override = default;

	void commonInit() override;

	size_t part1() override;

	size_t part2() override;

private:
	static bool registered;

	std::vector<std::string> recontructedMotherboard;

	char tryMatchTile(size_t row, size_t col);

	int simpleMdbReconstruct();

	void printMotherboard();
};
