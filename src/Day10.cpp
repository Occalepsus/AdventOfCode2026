#include "Day10.h"

#include "DayFactory.h"

#include <iostream>
#include <numeric>
#include <unordered_set>
#include <span>
#include <queue>
#include <functional>
#include <thread>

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
					path.append(1, Day10::getDirectionChar(static_cast<Day10::Direction>(dir)));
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

	// A* algorithm implementation for multiple starting points
	// Heuristic function takes the first tile of the vector of tiles and returns an estimated cost to reach the goal
	template<std::predicate<std::vector<Tile*> const&> HeuristicFunc>
	std::string astar(std::vector<Tile*> starts, HeuristicFunc const& heuristic)
	{
		const auto hashVector = [](std::vector<Tile*> const& vec) {
			std::size_t seed = vec.size();
			for (auto& i : vec) {
				seed ^= reinterpret_cast<size_t>(i) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
			}
			return seed;
		};

		const size_t startHash{ hashVector(starts) };
		std::unordered_map<size_t, std::vector<Tile*>> openTiles{ { startHash, starts } };

		std::unordered_map<size_t, std::string> pathToReach;

		std::unordered_map<size_t, size_t> gScore{ { startHash, 0 } }; // Hash of vector of tiles to gScore

		std::unordered_map<size_t, size_t> fScore{ { startHash, heuristic(starts) } }; // Hash of vector of tiles to fScore

		const auto getFScore = [&](size_t hash, std::vector<Tile*> const& tiles) {
			if (!fScore.contains(hash))
			{
				fScore[hash] = gScore[hash] + heuristic(tiles);
			}
			return fScore[hash];
		};

		while (!openTiles.empty())
		{
			// Current tile is the one with the lowest fScore
			auto current = openTiles.begin();
			size_t currentFScore{ getFScore(current->first, current->second) };
			for (auto candidate = std::next(current); candidate != openTiles.end(); ++candidate)
			{
				const size_t candidateFScore{ getFScore(candidate->first, candidate->second) };
				if (candidateFScore < currentFScore)
				{
					current = candidate;
					currentFScore = candidateFScore;
				}
			}
			const size_t currentHash{ current->first };
			std::vector<Tile*> currentTiles{ std::move(current->second) };
			if (currentTiles.empty())
			{
				break;
			}
			bool isGoalReached{ true };
			for (auto const& tile : currentTiles)
			{
				if (!tile->isFreeShelter)
				{
					isGoalReached = false;
					break;
				}
			}
			if (isGoalReached)
			{
				return pathToReach[currentHash];
			}

			openTiles.erase(current);
			const size_t tentativeGScore{ gScore[currentHash] + 1 };

			for (int8_t dir{ 0 }; dir < 4; ++dir)
			{
				std::vector<Tile*> nextTiles{ currentTiles };
				for (auto& tile : nextTiles)
				{
					if (tile->neighbors[dir] != nullptr)
					{
						tile = tile->neighbors[dir];
					}
				}

				if (nextTiles != currentTiles)
				{
					const size_t nextHash{ hashVector(nextTiles) };
					if (!gScore.contains(nextHash) || tentativeGScore < gScore[nextHash])
					{
						pathToReach[nextHash] = pathToReach[currentHash] + std::string(1, Day10::getDirectionChar(static_cast<Day10::Direction>(dir)));
						gScore[nextHash] = tentativeGScore;
						openTiles.try_emplace(nextHash, nextTiles);
					}
				}

			}
		}
		return "";
	}

	void computeBfs(Day10::Region const& region)
	{
		for (Tile* shelter : region.freeShelters)
		{
			std::queue<Tile*> bfsQueue;
			bfsQueue.push(shelter);
			while (!bfsQueue.empty())
			{
				Tile* currentTile{ bfsQueue.front() };
				bfsQueue.pop();

				for (int8_t dir{ 0 }; dir < 4; ++dir)
				{
					Tile* neighbor = currentTile->neighbors[dir];
					if (neighbor == nullptr || neighbor->distanceFromShelter != -1)
					{
						continue;
					}
					neighbor->distanceFromShelter = currentTile->distanceFromShelter + 1;
					neighbor->directionToShelter = static_cast<Day10::Direction>((dir + 2) % 4);
					bfsQueue.push(neighbor);
				}
			}
		}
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
	int regionId{ 0 };
	regions.back().regionId = regionId++;

	int row{ 0 };
	for (auto const& line : inputLines)
	{
		if (line.empty())
		{
			row = 0;
			regions.emplace_back();
			regions.back().regionId = regionId++;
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
				currentRegion.freeShelters.push_back(tile);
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
		computeBfs(region);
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
			regionScore += static_cast<size_t>(robot->distanceFromShelter + 1);
		}
		res *= regionScore;
	}

	return res;
}

size_t Day10::part2()
{
	std::atomic_size_t res{ 1 };

	std::vector<std::jthread> threads;

	for (const auto& region : regions)
	{
		auto threadFunc = [&res, &region]()
			{
				const auto heuristic = [](std::vector<Tile*> const& tiles) { return std::ranges::max(tiles, [](Tile* a, Tile* b) { return a->distanceFromShelter < b->distanceFromShelter; })->distanceFromShelter; };
				//const auto heuristic = [](std::vector<Tile*> const& tiles) { return std::accumulate(tiles.begin(), tiles.end(), -5, [](int acc, Tile* tile) { return acc + tile->distanceFromShelter; }); };
				std::string astarPath{ astar(region.robots, heuristic) };

				bool writeSuccess{ false };
				do
				{
					size_t resCopy{ res.load() };
					size_t mult{ resCopy * astarPath.length() };
					writeSuccess = res.compare_exchange_weak(resCopy, mult);
				} while (!writeSuccess);

				std::cout << "Region " << region.regionId << ", A* path length: " << astarPath.length() << "(" << astarPath << ")\n";
			};

		threads.emplace_back(threadFunc);
	}

	for (auto& thread : threads)
	{
		thread.join();
	}

	return res;
}
