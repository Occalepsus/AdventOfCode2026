#pragma once

#include "DayInterface.h"

#include <array>
#include <unordered_map>

class Day10 : public DayInterface
{
public:
	enum class Direction : uint8_t
	{
		up,
		right,
		down,
		left
	};

	struct Tile
	{
		Vector2D<int32_t> coordinates;

		// Neighbors are stored in the order of Direction enum
		std::array<Tile*, 4> neighbors{ nullptr, nullptr, nullptr, nullptr };

		bool isFreeShelter{ false };
	};

	struct Region
	{
		Region() = default;

		Region(const Region&) = delete;
		Region& operator=(const Region&) = delete;

		Region(Region&&) = default;
		Region& operator=(Region&&) = default;

		std::unordered_map<int64_t, std::unique_ptr<Tile>> tiles; // Key is calculated as (row << 32) | col

		std::vector<Tile*> robots;
	};

	Day10();

	~Day10() override = default;

	void commonInit() override;

	size_t part1() override;

	size_t part2() override;

private:
	static bool registered;

	std::vector<Region> regions;
};
