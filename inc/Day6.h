#pragma once

#include "DayInterface.h"
#include "Utilities.h"

#include <array>
#include <unordered_map>

class Day6 : public DayInterface
{
public:

	struct LightGridNode
	{
		int lightId{ 0 };

		std::array<LightGridNode*, 4> neighbors{ nullptr, nullptr, nullptr, nullptr };

		int countNeighbors() const;

		void addNeighbor(LightGridNode* neighbor);
	};

	using LightGrid = std::vector<std::vector<const LightGridNode*>>;

	struct CoordinatesTransformation
	{
		// The size of the grid is needed to swap the rows or columns, as it is done by subtracting the current row/column index from the grid size - 1.
		int gridSize{ 0 };

		// Get the grid modifiers to transform it to its target position and orientation
		// These modifiers are in order of application: transpose, swap columns, swap rows, offset
		bool transposeGrid{ false }; // i <- j and j <- i
		bool swapColumns{ false }; // i <- gridSize - 1 - i
		bool swapRows{ false }; // j <- gridSize - 1 - j
		Vector2D<int> gridOffset{ 0, 0 }; // i <- i + offset.x and j <- j + offset.y

		CoordinatesTransformation() = default;

		explicit CoordinatesTransformation(int gridSize) : gridSize(gridSize) {}

		Vector2D<int> getTransformedCoordinates(const Vector2D<int>& pos) const;
	};

	Day6();

	~Day6() override = default;

	size_t part1() override;

	size_t part2() override;

	void commonInit() override;

private:
	static bool registered;

	std::unordered_map<int, std::unique_ptr<LightGridNode>> lightGridNodes;

	// Get the untangled grid of lights, optionally using a lazy demi-grid (only the top-left half).
	LightGrid getUntangledGrid(bool lazyDemi = false) const;

	// Fill the top row and left column of the grid using the neighbors of the first element in the grid.
	void fillTopRowAndLeftColumn(LightGrid& lightGrid) const;

	// Fill and element in the grid using its top and left neighbors, supposing they are already filled.
	void fillElementInGrid(LightGrid& lightGrid, int row, int col) const;
};
