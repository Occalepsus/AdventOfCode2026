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

	struct TileVectorHash
	{
		size_t operator()(const std::vector<Tile*>& tiles) const
		{
			size_t seed = tiles.size();
			for (Tile* tile : tiles)
			{
				seed ^= std::hash<Tile*>{}(tile)
					+0x9e3779b9 + (seed << 6) + (seed >> 2);
			}
			return seed;
		}
	};
	
	struct AstarState
	{
		std::vector<Tile*> tiles;
		size_t gScore;
		size_t fScore;
		std::string pathToReach;
		friend std::strong_ordering operator<=>(const AstarState& lhs, const AstarState& rhs)
		{
			return lhs.fScore <=> rhs.fScore;
		}
	};
	
	// A* algorithm implementation for multiple starting points
	// Heuristic function takes the first tile of the vector of tiles and returns an estimated cost to reach the goal
	template<std::predicate<std::vector<Tile*> const&> HeuristicFunc>
	std::string astar(std::vector<Tile*> starts, HeuristicFunc const& heuristic)
	{
		// A priority queue to store the states to reach, ordered by their fScore and the path to reach them
		std::priority_queue<AstarState, std::vector<AstarState>, std::greater<>> statesToReach;
		statesToReach.emplace(starts, 0, static_cast<size_t>(heuristic(starts)), "");

		std::unordered_map<std::vector<Tile*>, size_t, TileVectorHash> gScore{ { starts, 0 } }; // Hash of vector of tiles to gScore

		std::unordered_map<std::vector<Tile*>, size_t, TileVectorHash> fScore{ { starts, heuristic(starts) } }; // Hash of vector of tiles to fScore

		const auto getFScore = [&](std::vector<Tile*> const& tiles) {
			if (!fScore.contains(tiles))
			{
				fScore[tiles] = gScore[tiles] + heuristic(tiles);
			}
			return fScore[tiles];
		};

		while (!statesToReach.empty())
		{
			// Current tile is the one with the lowest fScore (found at the top of the priority queue)
			AstarState currentState = statesToReach.top();
			statesToReach.pop();
			const size_t tentativeGScore{ currentState.gScore + 1 };

			bool isGoalReached{ true };
			for (auto const& tile : currentState.tiles)
			{
				if (!tile->isFreeShelter)
				{
					isGoalReached = false;
					break;
				}
			}
			if (isGoalReached)
			{
				return currentState.pathToReach;
			}

			// Generate neighbors by moving each tile in the current state in all four directions
			for (int8_t dir{ 0 }; dir < 4; ++dir)
			{
				std::vector<Tile*> nextTiles{ currentState.tiles };
				for (auto& tile : nextTiles)
				{
					if (tile->neighbors[dir] != nullptr)
					{
						tile = tile->neighbors[dir];
					}
				}

				if (nextTiles != currentState.tiles)
				{
					if (!gScore.contains(nextTiles) || tentativeGScore < gScore[nextTiles])
					{
						std::string pathToReach = currentState.pathToReach + std::string(1, Day10::getDirectionChar(static_cast<Day10::Direction>(dir)));
						gScore[nextTiles] = tentativeGScore;
						fScore[nextTiles] = tentativeGScore + heuristic(nextTiles);
						statesToReach.emplace(nextTiles, tentativeGScore, getFScore(nextTiles), pathToReach);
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

#define USE_MULTITHREADING_DAY10

size_t Day10::part2()
{
	std::atomic_size_t res{ 1 };

#ifdef USE_MULTITHREADING_DAY10
	std::vector<std::jthread> threads;
#endif // USE_MULTITHREADING_DAY10

	for (const auto& region : regions)
	{
		auto threadFunc = [&res = res, &region = region]()
			{
				const auto heuristic = [](std::vector<Tile*> const& tiles) { return std::ranges::max(tiles, [](Tile* a, Tile* b) { return a->distanceFromShelter < b->distanceFromShelter; })->distanceFromShelter; };
				std::string astarPath{ astar(region.robots, heuristic) };

				bool writeSuccess{ false };
				do
				{
					size_t resCopy{ res.load() };
					size_t mult{ resCopy * astarPath.length() };
					writeSuccess = res.compare_exchange_weak(resCopy, mult);
				} while (!writeSuccess);

				std::cout << "Region " << region.regionId << ", A* path length: " << astarPath.length() << " (" << astarPath << ")\n";
			};
#ifdef USE_MULTITHREADING_DAY10
		threads.emplace_back(threadFunc);
#else
		threadFunc();
#endif // USE_MULTITHREADING_DAY10

	}

#ifdef USE_MULTITHREADING_DAY10
	for (auto& thread : threads)
	{
		thread.join();
	}
#endif // USE_MULTITHREADING_DAY10

	return res;
}
