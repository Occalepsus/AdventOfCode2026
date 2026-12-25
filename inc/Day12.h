#pragma once

#include "DayInterface.h"

#include <array>
#include <unordered_map>
#include <unordered_set>
#include <functional>

class Day12 : public DayInterface
{
public:

	using coord_t = size_t;
	using Tile = Vector2D<coord_t>;
	using RoomLayout = std::vector<std::vector<char>>;
	constexpr static int totalExpansionCount{ 9 };

	struct RoomTileNode
	{
		Tile coordinates;

		bool isEntrance{ false };

		Utilities::Direction entranceSide{ Utilities::Direction::up };

		std::unordered_map<RoomTileNode*, coord_t> neighborsDist;
	};

	struct Room
	{
		char roomIdentifier{ 0 };

		RoomLayout templateLayout;

		RoomLayout roomLayout;

		std::array<std::unordered_set<std::unique_ptr<RoomTileNode>>, totalExpansionCount + 1> nestedLevelNodes;

		// For each nested level, then for each side, stores all entrances in the room as RoomTileNodes
		// RoomTileNode coordinates are in the room local coordinate system for the given level
		//std::array<std::array<std::vector<RoomTileNode*>, 4>, maxRoomNestingLevel> nestedRoomEntrances;

		// Reduces the RoomTileNodes at the given level by removing all nodes that are not entrances and relinking entrances to each other if needed
		void reduceRoomNodesAtLevel(int level);
	};

	Day12();

	~Day12() override = default;

	void commonInit() override;

	size_t part1() override;

	size_t part2() override;

private:
	static bool registered;

	int roomSize{ 0 };

	std::unordered_map<char, Room> rooms;

	Room extractRoomFromInput(size_t startIndex) const;

	void resolveRoomDepthLevel(Room& room, int level) const;
};
