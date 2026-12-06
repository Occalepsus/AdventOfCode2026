#include "Day6.h"

#include "DayFactory.h"

#include <iostream>
#include <cmath>

int Day6::LightGridNode::countNeighbors() const
{
	for (int i = 0; i < 4; ++i)
	{
		if (neighbors[i] == nullptr)
		{
			return i;
		}
	}
	return 4;
}

void Day6::LightGridNode::addNeighbor(LightGridNode* neighbor)
{
	neighbors[countNeighbors()] = neighbor;
}

Vector2D<int> Day6::CoordinatesTransformation::getTransformedCoordinates(const Vector2D<int>& pos) const
{
	Vector2D transformedPos{ pos };

	if (transposeGrid)
	{
		transformedPos = transformedPos.transpose();
	}
	if (swapColumns)
	{
		transformedPos.x = gridSize - 1 - transformedPos.x;
	}
	if (swapRows)
	{
		transformedPos.y = gridSize - 1 - transformedPos.y;
	}
	transformedPos += gridOffset;

	return transformedPos;
}

bool Day6::registered = []() {
	DayFactory::get().registerDay(6, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day6>();
		});
	return true;
}();

Day6::Day6()
	: DayInterface(6)
{}

size_t Day6::part1()
{
	LightGrid lightGrid{ getUntangledGrid(true) };

	size_t middle{ lightGrid.size() / 2 };

	return lightGrid[middle][middle]->lightId;
}

size_t Day6::part2()
{
	// Const parameters for the target positions and vectors
	constexpr Vector2D target1Pos(47, 30);
	constexpr Vector2D target2Pos(29, 59);
	constexpr Vector2D target3Pos(56, 35);
	constexpr Vector2D target12Vector{ target2Pos - target1Pos };
	constexpr Vector2D target13Vector{ target3Pos - target1Pos };

	LightGrid lightGrid{ getUntangledGrid(false) };

	Vector2D light1Pos{ 0, 0 };
	Vector2D light2Pos{ 0, 0 };
	Vector2D light3Pos{ 0, 0 };
	Vector2D light2026Pos{ 0, 0 };
	
	for (size_t row{ 0 }; row < lightGrid.size(); ++row)
	{
		for (size_t col{ 0 }; col < lightGrid[row].size(); ++col)
		{
			switch (lightGrid[row][col]->lightId)
			{
			case 1:
				light1Pos.x = static_cast<int>(row);
				light1Pos.y = static_cast<int>(col);
				break;
			case 2:
				light2Pos.x = static_cast<int>(row);
				light2Pos.y = static_cast<int>(col);
				break;
			case 3:
				light3Pos.x = static_cast<int>(row);
				light3Pos.y = static_cast<int>(col);
				break;
			case 2026:
				light2026Pos.x = static_cast<int>(row);
				light2026Pos.y = static_cast<int>(col);
				break;
			default:
				break;
			}
		}
	}

	const Vector2D light12Vector{ light2Pos - light1Pos };
	const Vector2D light13Vector{ light3Pos - light1Pos };

	CoordinatesTransformation transformation(static_cast<int>(lightGrid.size()));

	// 1) Check if the grid has to be transposed, using std::abs to ignore col or row swaps
	if (std::abs(light12Vector.x) == std::abs(target12Vector.y)
		&& std::abs(light12Vector.y) == std::abs(target12Vector.x)
		&& std::abs(light13Vector.x) == std::abs(target13Vector.y)
		&& std::abs(light13Vector.y) == std::abs(target13Vector.x))
	{
		transformation.transposeGrid = true;
	}

	// 2) Check if the grid has to be swapped in columns
	if (transformation.getTransformedCoordinates(light12Vector).x == -target12Vector.x
		&& transformation.getTransformedCoordinates(light13Vector).x == -target13Vector.x)
	{
		transformation.swapColumns = true;
	}

	// 3) Check if the grid has to be swapped in rows
	if (transformation.getTransformedCoordinates(light12Vector).y == -target12Vector.y
		&& transformation.getTransformedCoordinates(light13Vector).y == -target13Vector.y)
	{
		transformation.swapRows = true;
	}

	// 4) Get the offset to apply to the grid
	transformation.gridOffset = target1Pos - transformation.getTransformedCoordinates(light1Pos);

	Vector2D transformedLight2026Pos{ transformation.getTransformedCoordinates(light2026Pos) };
	std::cout << "Transformed light 2026 position: (" << transformedLight2026Pos.x << ", " << transformedLight2026Pos.y << ")\n";

	return 0;
}

void Day6::commonInit()
{
	// Parse each line
	for (std::string const& line : inputLines)
	{
		size_t dashPos{ line.find_first_of('-') };
		int lightId{ std::stoi(line.substr(0, dashPos)) };
		LightGridNode* node{ lightGridNodes.try_emplace(lightId, std::make_unique<LightGridNode>(lightId)).first->second.get() }; // Get or create the node for the lightId

		size_t neighborStartPos{ dashPos + 1 };
		size_t neighborEndPos{ 0 };
		while (neighborEndPos != std::string::npos)
		{
			neighborEndPos = line.find_first_of(',', neighborStartPos);
			int neighborId{ std::stoi(line.substr(neighborStartPos, neighborEndPos - neighborStartPos)) };

			LightGridNode* neighborNode{ lightGridNodes.try_emplace(neighborId, std::make_unique<LightGridNode>(neighborId)).first->second.get() }; // Same, get if it exists, create it if not

			node->addNeighbor(neighborNode);
			neighborNode->addNeighbor(node);

			neighborStartPos = neighborEndPos + 1;
		}
	}
}

Day6::LightGrid Day6::getUntangledGrid(bool lazyDemi) const
{
	// Create a 2D grid of LightGridNode that is untangled
	int gridSize{ static_cast<int>(std::sqrt(lightGridNodes.size())) };
	std::vector<std::vector<const LightGridNode*>> lightGrid(gridSize, std::vector<const LightGridNode*>(gridSize, nullptr));

	fillTopRowAndLeftColumn(lightGrid);

	for (int row{ 1 }; row < gridSize; ++row)
	{
		for (int col{ 1 }; !lazyDemi && col < gridSize || col + row < gridSize ; ++col)
		{
			fillElementInGrid(lightGrid, row, col);
		}
	}

	return lightGrid;
}

void Day6::fillTopRowAndLeftColumn(LightGrid& lightGrid) const
{
	// First step: Find a corner, it has only 2 neighbors. It will be the top-left corner of the grid.
	for (auto const& [_, node] : lightGridNodes)
	{
		if (node->countNeighbors() == 2)
		{
			lightGrid[0][0] = node.get();
			break;
		}
	}

	// Second step, search for the two other corners, top-right and bottom-left, and place them in the grid.
	lightGrid[0][1] = lightGrid[0][0]->neighbors[0];
	lightGrid[1][0] = lightGrid[0][0]->neighbors[1];

	for (int i{ 1 }; i < lightGrid.size() - 1; ++i)
	{
		const LightGridNode* currentTopRowNode{ lightGrid[0][i] };
		const LightGridNode* previousTopRowNode{ lightGrid[0][i - 1] };
		const LightGridNode* newTopRowNeighbor{ nullptr };
		for (int neighborId{ 0 }; neighborId < 4; ++neighborId)
		{
			const LightGridNode* neighbor{ currentTopRowNode->neighbors[neighborId] };
			if (neighbor->countNeighbors() <= 3 && neighbor != previousTopRowNode)
			{
				newTopRowNeighbor = neighbor;
				break;
			}
		}
		lightGrid[0][i + 1] = newTopRowNeighbor;

		const LightGridNode* currentLeftColumnNode{ lightGrid[i][0] };
		const LightGridNode* previousLeftColumnNode{ lightGrid[i - 1][0] };
		const LightGridNode* newLeftColumnNeighbor{ nullptr };
		for (int neighborId{ 0 }; neighborId < 4; ++neighborId)
		{
			const LightGridNode* neighbor{ currentLeftColumnNode->neighbors[neighborId] };
			if (neighbor->countNeighbors() <= 3 && neighbor != previousLeftColumnNode)
			{
				newLeftColumnNeighbor = neighbor;
				break;
			}
		}
		lightGrid[i + 1][0] = newLeftColumnNeighbor;
	}
}

void Day6::fillElementInGrid(LightGrid& lightGrid, int row, int col) const
{
	if (row < 0 || row >= static_cast<int>(lightGrid.size()) || col < 0 || col >= static_cast<int>(lightGrid[0].size()))
	{
		return;
	}

	const LightGridNode* topNeighbor{ lightGrid[row - 1][col] };
	const LightGridNode* leftNeighbor{ lightGrid[row][col - 1] };
	if (topNeighbor == nullptr || leftNeighbor == nullptr)
	{
		return;
	}

	for (const LightGridNode* topNeighborNeighbor : topNeighbor->neighbors)
	{
		if (auto it{ std::ranges::find(leftNeighbor->neighbors, topNeighborNeighbor) };
			it != std::end(leftNeighbor->neighbors)
			&& lightGrid[row - 1][col - 1] != topNeighborNeighbor) // Make sure we don't place the top-left neighbor in the current position
		{
			lightGrid[row][col] = topNeighborNeighbor;
			return;
		}
	}
}