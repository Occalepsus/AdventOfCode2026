#pragma once

#include "DayInterface.h"
#include "Utilities.h"

#include <array>
#include <bitset>

class Day9 : public DayInterface
{
public:
	enum class Direction : int8_t
	{
		looping = -1, // special value to indicate that the circuit loops
		up = 0,
		right,
		down,
		left
	};

	struct Tile
	{
		using coord_t = int64_t;

		// The coordinates of this tile in the motherboard
		Vector2D<coord_t> coordinates;

		// The neighbors of this tile, in the order of the Direction enum, nullptr if the neighbor is blocked
		std::array<Tile*, 4> neighbors{ nullptr, nullptr, nullptr, nullptr };

		// The links of this tile, in the order of the Direction enum, true if the link is connected
		std::bitset<4> links;

		// The number of blocked directions for this tile
		uint8_t obstructionsCount{ 0 };

		// The number of connected directions for this tile
		uint8_t connectionsCount{ 0 };

		// The tile that is the head of the group of tiles that are connected to this tile, nullptr if this is the head of its group
		// NOTE: This can point to a tile that is not really the head of the group, but accessing it recursively will eventually lead to the head of the group
		mutable Tile* tileGroupHead{ nullptr };

		// Get the head of the group of tiles that are connected to this tile, using path compression to speed up future accesses
		Tile* getTileGroupHead();

		// Check if this tile is in the same group as another tile
		inline bool areInSameGroup(Tile* other) { return getTileGroupHead() == other->getTileGroupHead(); }

		// Link this tile to its neighbor in the given direction, and link the neighbor back to this tile, this does not check for early loops
		// Returns true if the neighbor was linked, false if the neighbor was nullptr
		bool linkToNeighbor(Direction dir);

		void updateObstructionsAround();

		char getTileChar() const;
	};

	Day9();

	~Day9() override = default;

	void commonInit() override;

	size_t part1() override;

	size_t part2() override;

private:
	static bool registered;

	std::vector<std::unique_ptr<Tile>> motherboardTiles;

	// Reconstructs the motherboard by following the two first reconstruction rules, returns the number of updated tiles
	int simpleMdbReconstruct();

	// Reconstructs the motherboard by following the three reconstruction rules, returns the number of updated tiles
	int advancedMdbReconstruct();

	// Computes the score of the motherboard
	size_t computeMotherboardScore() const;

	// Prints the recontructedMotherboard to the standard output
	void printMotherboard() const;
};
