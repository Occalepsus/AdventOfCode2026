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

	enum class Direction : int8_t
	{
		looping = -1, // special value to indicate that the circuit loops
		left = 0,
		right,
		up,
		down
	};

	// Connections in the order of { left, right, top, bottom }
	using TileConnections = std::array<Connection, 4>;

	struct UnsureInsertion
	{
		size_t row;
		size_t col;
		Direction incomingDirection;
		Direction triedDirection;
	};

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
