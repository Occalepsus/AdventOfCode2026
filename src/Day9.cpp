#include "Day9.h"

#include "DayFactory.h"

#include <iostream>
#include <unordered_map>

namespace
{
	// A map that associates each tile character with its corresponding connections in the reverse order of the Direction enum (right bit is up, left bit is left)
	// The dot cannot be used in this map since it needs to know the connections of its neighbors to determine its own connections
	const std::unordered_map<uint32_t, char> linksToCharMap
	{
		{ 0b0000, '#' },
		{ 0b0101, '|' },
		{ 0b1010, '-' },
		{ 0b0110, 'F' },
		{ 0b1100, '7' },
		{ 0b0011, 'L' },
		{ 0b1001, 'J' }
	};

	// A map that associates each tile character with its score
	const std::unordered_map<uint32_t, uint8_t> linksToScoreMap
	{
		{ 0b0000, 0 },
		{ 0b0101, 2 },
		{ 0b1010, 3 },
		{ 0b0110, 5 },
		{ 0b1100, 7 },
		{ 0b0011, 11 },
		{ 0b1001, 13 }
	};
}

Day9::Tile* Day9::Tile::getTileGroupHead()
{
	if (tileGroupHead == nullptr || tileGroupHead == this)
	{
		return this;
	}
	else
	{
		Tile* head{ tileGroupHead->getTileGroupHead() };
		tileGroupHead = head; // Path compression
		return head;
	}
}

bool Day9::Tile::linkToNeighbor(Direction dir)
{
	if (connectionsCount >= 2)
	{
		return false; // This tile already has 2 connections, cannot link to another neighbor
	}

	if (links.test(std::to_underlying(dir)))
	{
		return false; // This tile is already linked to the neighbor in this direction
	}

	if (Tile* neighbor{ neighbors[std::to_underlying(dir)] }; neighbor != nullptr)
	{
		links.set(std::to_underlying(dir), true);
		neighbor->links.set(std::to_underlying(static_cast<Direction>((std::to_underlying(dir) + 2) % 4)), true);
		++connectionsCount;
		++neighbor->connectionsCount;

		updateObstructionsAround();
		neighbor->updateObstructionsAround();

		// Link the neighbor's group to this tile's group
		neighbor->getTileGroupHead()->tileGroupHead = getTileGroupHead();

		return true;
	}
	return false;
}

void Day9::Tile::updateObstructionsAround()
{
	// Update only if this tile has 2 connections and is not already blocked in the other 2 directions
	if (connectionsCount == 2 && obstructionsCount != 2)
	{
		for (uint8_t i{ 0 }; i < 4; ++i)
		{
			if (!links.test(i) && neighbors[i] != nullptr)
			{
				neighbors[i]->neighbors[(i + 2) % 4] = nullptr; // Block the neighbor's link back to this tile
				++neighbors[i]->obstructionsCount;
				neighbors[i] = nullptr; // Block this tile's link to the neighbor
				++obstructionsCount;
			}
		}
	}
}

char Day9::Tile::getTileChar() const
{
	if (connectionsCount == 2 && obstructionsCount == 2)
	{
		return linksToCharMap.at(links.to_ulong());
	}
	return '.';
}

bool Day9::registered = []() {
	DayFactory::get().registerDay(9, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day9>();
		});
	return true;
}();

Day9::Day9()
	: DayInterface(9)
{
}

void Day9::commonInit()
{
	using enum Direction;

	std::vector<std::vector<Tile*>> tileGrid(inputLines.size(), std::vector<Tile*>(inputLines[0].size(), nullptr));


	// First pass: create all tiles and store them in a map for easy access
	for (Tile::coord_t row{ 0 }; row < static_cast<Tile::coord_t>(inputLines.size()); ++row)
	{
		for (Tile::coord_t col{ 0 }; col < static_cast<Tile::coord_t>(inputLines[row].size()); ++col)
		{
			if (char tileChar{ inputLines[row][col] }; tileChar != '#')
			{
				auto const& newTile{ motherboardTiles.emplace_back(std::make_unique<Tile>(Vector2D<Tile::coord_t>{col, row})) };
				tileGrid[row][col] = newTile.get();
			}
		}
	}

	// Second pass: set neighbors for each tile
	for (auto const& tile : motherboardTiles)
	{
		constexpr std::array<Vector2D<Tile::coord_t>, 4> directions{
			Vector2D<Tile::coord_t>{0, -1}, // up
			Vector2D<Tile::coord_t>{1, 0},  // right
			Vector2D<Tile::coord_t>{0, 1},  // down
			Vector2D<Tile::coord_t>{-1, 0}  // left
		};

		// Set neighbors around the current tile, an obstruction does not exist in the tileMap, so it will be set to nullptr
		// No need to check for out of bounds since the tile will not exist in the tileMap if it is out of bounds

		for (int dir{ 0 }; dir < 4; ++dir)
		{
			
			if (Vector2D<Tile::coord_t> neighborCoord{ tile->coordinates + directions[dir] };
				neighborCoord.x >= 0 && neighborCoord.x < static_cast<Tile::coord_t>(tileGrid[0].size()) &&
				neighborCoord.y >= 0 && neighborCoord.y < static_cast<Tile::coord_t>(tileGrid.size()))
			{
				tile->neighbors[dir] = tileGrid[neighborCoord.y][neighborCoord.x];
			}

			if (tile->neighbors[dir] == nullptr)
			{
				++tile->obstructionsCount;
			}
		}
	}

	// Third pass: connect tiles based on their characters
	for (auto const& tile : motherboardTiles)
	{
		// Connect the tile to its neighbors if they are not blocked
		char tileChar{ inputLines[tile->coordinates.y][tile->coordinates.x] };
		switch (tileChar)
		{
		case '|':
			tile->linkToNeighbor(up);
			tile->linkToNeighbor(down);
			break;
		case '-':
			tile->linkToNeighbor(left);
			tile->linkToNeighbor(right);
			break;
		case 'F':
			tile->linkToNeighbor(right);
			tile->linkToNeighbor(down);
			break;
		case '7':
			tile->linkToNeighbor(left);
			tile->linkToNeighbor(down);
			break;
		case 'L':
			tile->linkToNeighbor(up);
			tile->linkToNeighbor(right);
			break;
		case 'J':
			tile->linkToNeighbor(up);
			tile->linkToNeighbor(left);
			break;
		default:
			break; // Do nothing for '.' and '#'
		}
	}
}


size_t Day9::part1()
{
	int updatedCount{ 1 };
	while (updatedCount > 0)
	{
		updatedCount = simpleMdbReconstruct();
#ifdef _DEBUG
		std::cout << "Updated " << updatedCount << " tiles\n";
		printMotherboard();
#endif
	}

	return computeMotherboardScore();
}

size_t Day9::part2()
{
	int updatedCount{ 1 };
	while (updatedCount > 0)
	{
		updatedCount = advancedMdbReconstruct();
#ifdef _DEBUG
		std::cout << "Updated " << updatedCount << " tiles\n";
		printMotherboard();
#endif
	}

	return computeMotherboardScore();
}

int Day9::simpleMdbReconstruct()
{
	int updatedCount{ 0 };
	for (auto const& tilePtr : motherboardTiles)
	{
		// First rule : connect a tile to its neighbors when exactly two of them a connected to this
		// Applied automatically when linking tiles

		// Second rule : connect a tile to its two neighbors when the other directions are blocked
		if (tilePtr->connectionsCount != 2 && tilePtr->obstructionsCount == 2)
		{
			for (uint8_t i{ 0 }; i < 4; ++i)
			{
				if (!tilePtr->links.test(i) && tilePtr->neighbors[i] != nullptr)
				{
					tilePtr->linkToNeighbor(static_cast<Direction>(i));
					++updatedCount;
				}
			}
		}
	}
	return updatedCount;
}

int Day9::advancedMdbReconstruct()
{
	int updatedCount{ 0 };
	for (auto const& tilePtr : motherboardTiles)
	{
		// First rule: connect a tile to its neighbors when exactly two of them a connected to this
		// Applied automatically when linking tiles

		// Second rule: connect a tile to its two neighbors when the other directions are blocked
		if (tilePtr->connectionsCount != 2 && tilePtr->obstructionsCount == 2)
		{
			for (uint8_t i{ 0 }; i < 4; ++i)
			{
				if (!tilePtr->links.test(i) && tilePtr->neighbors[i] != nullptr)
				{
					tilePtr->linkToNeighbor(static_cast<Direction>(i));
					++updatedCount;
				}
			}
		}

		// Third rule: connect a tile that has one neighbor, one obstruction and exactly one free tile which is not in the same group as this tile
		if (tilePtr->connectionsCount == 1 && tilePtr->obstructionsCount == 1)
		{
			// Get the candidate for linking, and get if the other neighbor is in the same group as this tile
			const Tile* neighborInSameGroup{ nullptr };
			const Tile* neighborLinkCandidate{ nullptr };
			Direction candidateDirection{ Direction::up };

			for (uint8_t i{ 0 }; i < 4; ++i)
			{
				if (!tilePtr->links.test(i) && tilePtr->neighbors[i] != nullptr)
				{
					if (tilePtr->areInSameGroup(tilePtr->neighbors[i]))
					{
						neighborInSameGroup = tilePtr->neighbors[i];

					}
					else
					{
						neighborLinkCandidate = tilePtr->neighbors[i];
						candidateDirection = static_cast<Direction>(i);
					}
				}
			}

			if (neighborInSameGroup != nullptr && neighborLinkCandidate != nullptr)
			{
				// Link to the candidate
				tilePtr->linkToNeighbor(candidateDirection);
				++updatedCount;
			}
		}
	}
	return updatedCount;
}

size_t Day9::computeMotherboardScore() const
{
	int64_t motherboardScore{ 0 };
	for (const auto& tile : motherboardTiles)
	{
		if (tile->connectionsCount == 2 && tile->obstructionsCount == 2)
		{
			int64_t multiplier{ 1LL + tile->coordinates.y + tile->coordinates.x * 1000LL };
			motherboardScore += linksToScoreMap.at(tile->links.to_ulong()) * multiplier;
		}
	}
	return motherboardScore;
}

void Day9::printMotherboard() const
{
	std::vector<std::string> recontructedMotherboard{ inputLines.size(), std::string(inputLines[0].size(), '#') };

	for (auto const& tilePtr : motherboardTiles)
	{
		recontructedMotherboard[tilePtr->coordinates.y][tilePtr->coordinates.x] = tilePtr->getTileChar();
	}

	for (const auto& row : recontructedMotherboard)
	{
		std::cout << row << "\n";
	}
}
