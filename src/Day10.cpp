#include "Day10.h"

#include "DayFactory.h"

#include <unordered_set>
#include <span>

namespace
{
	using Tile = Day10::Tile;

	std::string getPathFromTiles(std::span<Tile*> const& tiles)
	{
		std::string path;

		for (size_t i{ 0 }; i < tiles.size() - 1; ++i)
		{
			for (int8_t dir{ 0 }; dir < 4; ++dir)
			{
				if (tiles[i]->neighbors[dir] == tiles[i + 1])
				{
					switch (static_cast<Day10::Direction>(dir))
					{
					case Day10::Direction::up:
						path.append("U");
						break;
					case Day10::Direction::right:
						path.append("R");
						break;
					case Day10::Direction::down:
						path.append("D");
						break;
					case Day10::Direction::left:
						path.append("L");
						break;
					default:
						break;
					}
				}
			}
		}
		return path;
	}

	std::vector<Tile*> reconstructPath(std::unordered_map<Tile*, Tile*> const& fromTiles, Tile* currentTile)
	{
		std::vector path{ currentTile };
		while (fromTiles.contains(currentTile))
		{
			currentTile = fromTiles.at(currentTile);
			path.push_back(currentTile);
		}
		std::reverse(path.begin(), path.end());
		return path;
	}

	std::string astar(Tile* start)
	{
		std::unordered_set<Tile*> openTiles{ start };

		std::unordered_map<Tile*, Tile*> fromTiles;

		std::unordered_map<Tile*, size_t> gScore{ { start, 0 } };

		while (!openTiles.empty())
		{
			// Current tile is the one with the lowest fScore
			Tile* currentTile{ nullptr };
			for (auto const& tile : openTiles)
			{
				if (currentTile == nullptr || gScore[tile] < gScore[currentTile])
				{
					currentTile = tile;
				}
			}
			if (currentTile == nullptr)
			{
				break;
			}
			if (currentTile->isFreeShelter)
			{
				std::vector<Tile*> path{ reconstructPath(fromTiles, currentTile) };
				return getPathFromTiles(path);
			}

			openTiles.erase(currentTile);

			for (Tile* neighbor : currentTile->neighbors)
			{
				if (neighbor == nullptr)
				{
					continue;
				}
				size_t tentativeGScore{ gScore[currentTile] + 1 };
				if (!gScore.contains(neighbor) || tentativeGScore < gScore[neighbor])
				{
					fromTiles[neighbor] = currentTile;
					gScore[neighbor] = tentativeGScore;
					openTiles.insert(neighbor);
				}
			}
		}
		return "";
	}
}

bool Day10::registered = []() {
	DayFactory::get().registerDay(10, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day10>();
		});
	return true;
}();

Day10::Day10()
	: DayInterface(10)
{}

void Day10::commonInit()
{
	regions.emplace_back();

	int row{ 0 };
	for (auto const& line : inputLines)
	{
		if (line.empty())
		{
			row = 0;
			regions.emplace_back();
			continue;
		}

		Region& currentRegion = regions.back();
		for (size_t col{ 0 }; col < line.size(); ++col)
		{
			char c = line[col];
			Tile* tile = nullptr;
			if (c != '#')
			{
				auto [iter, inserted] { currentRegion.tiles.try_emplace(static_cast<int64_t>(row) << 32 | col, std::make_unique<Tile>(Vector2D(row, static_cast<int32_t>(col)))) };
				tile = iter->second.get();
			}

			if (c == '@')
			{
				currentRegion.robots.push_back(tile);

			}
			else if (c == 'S')
			{
				tile->isFreeShelter = true;
			}
		}
		++row;
	}

	// Link neighbors for each tile in each region
	for (auto& region : regions)
	{
		for (auto const& [_, tilePtr] : region.tiles)
		{
			Tile* tile = tilePtr.get();
			for (int8_t dir{ 0 }; dir < 4; ++dir)
			{
				int32_t neighborRow{ tile->coordinates.x };
				int32_t neighborCol{ tile->coordinates.y };
				switch (static_cast<Direction>(dir))
				{
				case Direction::up:
					--neighborRow;
					break;
				case Direction::right:
					++neighborCol;
					break;
				case Direction::down:
					++neighborRow;
					break;
				case Direction::left:
					--neighborCol;
					break;
				default:
					break;
				}
				int64_t neighborKey{ static_cast<int64_t>(neighborRow) << 32 | neighborCol };
				tile->neighbors[std::to_underlying(static_cast<Direction>(dir))] = region.tiles.contains(neighborKey) ? region.tiles.at(neighborKey).get() : nullptr;
			}
		}
	}
}

size_t Day10::part1()
{
	size_t res{ 1 };

	for (const auto& region : regions)
	{
		size_t regionScore{ 0 };
		for (const auto& robot : region.robots)
		{
			regionScore += astar(robot).length();
		}
		res *= regionScore;
	}

	return res;
}

size_t Day10::part2()
{
	size_t res{ 0 };

	return res;
}
