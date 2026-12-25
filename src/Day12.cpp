#include "Day12.h"

#include "DayFactory.h"
#include "Utilities.h"

#include <utility>
#include <algorithm>
#include <limits>

namespace
{
	const std::string roomLinePrefix{ "Room \"" };
}

void Day12::Room::reduceRoomNodesAtLevel(int level)
{
	for (std::unique_ptr<RoomTileNode> const& node : nestedLevelNodes[level])
	{
		if (node->isEntrance)
		{
			continue;
		}

		// For each pair of neighbors, link them together if they are not already linked or if the new distance is shorter than the existing one
		for (auto neighborIt{ node->neighborsDist.begin() }; neighborIt != node->neighborsDist.end(); ++neighborIt)
		{
			RoomTileNode* neighborNode = neighborIt->first;

			for (auto otherNeighborIt{ neighborIt }; otherNeighborIt != node->neighborsDist.end(); ++otherNeighborIt)
			{
				if (neighborIt == otherNeighborIt)
				{
					continue;
				}

				RoomTileNode* otherNeighborNode = otherNeighborIt->first;
				coord_t neighborsDistance = neighborIt->second + otherNeighborIt->second;

				// Link the two neighbors together if they are not already linked
				if (!neighborNode->neighborsDist.contains(otherNeighborNode))
				{
					neighborNode->neighborsDist.emplace(otherNeighborNode, neighborsDistance);
					otherNeighborNode->neighborsDist.emplace(neighborNode, neighborsDistance);
				}
				else if (neighborNode->neighborsDist.at(otherNeighborNode) > neighborsDistance)
				{
					neighborNode->neighborsDist.at(otherNeighborNode) = neighborsDistance;
					otherNeighborNode->neighborsDist.at(neighborNode) = neighborsDistance;
				}
			}

			if (neighborNode)
			{
				neighborNode->neighborsDist.erase(node.get());
			}
		}
		node->neighborsDist.clear();
	}

	// Remove all non-entrance nodes from the nestedLevelNodes at the given level
	std::erase_if(nestedLevelNodes[level], [](const std::unique_ptr<RoomTileNode>& node) {
		return !node->isEntrance;
	});

	// Remove all dead-end nodes from the nestedLevelNodes at the given level (the ones that have no neighbors)
	std::erase_if(nestedLevelNodes[level], [](const std::unique_ptr<RoomTileNode>& node) {
		return node->neighborsDist.empty();
	});
}

bool Day12::registered = []() {
	DayFactory::get().registerDay(12, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day12>();
		});
	return true;
}();

Day12::Day12()
	: DayInterface(12)
{}

void Day12::commonInit()
{
	roomSize = static_cast<int>(inputLines[2].size());

	size_t roomIndex{ 0 };

	while (roomIndex < inputLines.size())
	{
		Room room = extractRoomFromInput(roomIndex);
		roomIndex += 5ULL + 2ULL * roomSize;

		rooms.try_emplace(room.roomIdentifier, std::move(room));
	}
}

size_t Day12::part1()
{
	for (int depthLevel{ 1 }; depthLevel < totalExpansionCount; ++depthLevel)
	{
		for (auto& [roomIdentifier, room] : rooms)
		{
			resolveRoomDepthLevel(room, depthLevel);
		}
	}
	
	Room& roomT{ rooms.at('T') };
	
	resolveRoomDepthLevel(roomT, totalExpansionCount);

	size_t res{ std::numeric_limits<size_t>::max() };

	for (auto const& roomEntrance : roomT.nestedLevelNodes[totalExpansionCount])
	{
		if (roomEntrance->entranceSide != Utilities::Direction::left)
		{
			continue;
		}

		for (const auto& [neighbor, distance] : roomEntrance->neighborsDist)
		{
			if (neighbor->entranceSide == Utilities::Direction::right && distance < res)
			{
				res = distance;
			}
		}
	}

	return res;
}

size_t Day12::part2()
{
	size_t res{ 0 };

	return res;
}

Day12::Room Day12::extractRoomFromInput(size_t startIndex) const
{
	Room room;

	room.roomIdentifier = inputLines[startIndex][roomLinePrefix.size()];
	
	// Create the RoomTileNodes for the room layout and link them together based on the room layout
	auto& roomTileNodes = room.nestedLevelNodes[0];

	// This is a grid of RoomTileNodes that will be used to link the RoomTileNodes together based on the room layout
	std::vector<std::vector<RoomTileNode*>> roomNodeGrid{};

	for (size_t rowIndex{ 0 }; rowIndex < roomSize; ++rowIndex)
	{
		std::string const& templateRow = inputLines[startIndex + 2 + rowIndex];
		room.templateLayout.emplace_back(templateRow.begin(), templateRow.end());

		std::string const& layoutRow = inputLines[startIndex + 2 + roomSize + 1 + rowIndex];
		room.roomLayout.emplace_back(layoutRow.begin(), layoutRow.end());

		roomNodeGrid.emplace_back();

		for (size_t colIndex{ 0 }; colIndex < roomSize; ++colIndex)
		{
			RoomTileNode* roomTileNode = roomTileNodes.emplace(std::make_unique<RoomTileNode>(Tile{ colIndex, rowIndex })).first->get();
			roomNodeGrid.back().emplace_back(roomTileNode);
		}
	}

	for (int rowIndex{ 0 }; rowIndex < roomSize; ++rowIndex)
	{
		for (int colIndex{ 0 }; colIndex < roomSize; ++colIndex)
		{
			RoomTileNode* currentNode = roomNodeGrid[rowIndex][colIndex];
			if (room.roomLayout[rowIndex][colIndex] == '#')
			{
				continue;
			}
			// Check neighbors and add them to the current node's neighborsDist if they are not walls
			if (rowIndex > 0 && room.roomLayout[rowIndex - 1][colIndex] != '#')
			{
				currentNode->neighborsDist.emplace(roomNodeGrid[rowIndex - 1][colIndex], 1);
			}
			if (rowIndex < roomSize - 1 && room.roomLayout[rowIndex + 1][colIndex] != '#')
			{
				currentNode->neighborsDist.emplace(roomNodeGrid[rowIndex + 1][colIndex], 1);
			}
			if (colIndex > 0 && room.roomLayout[rowIndex][colIndex - 1] != '#')
			{
				currentNode->neighborsDist.emplace(roomNodeGrid[rowIndex][colIndex - 1], 1);
			}
			if (colIndex < roomSize - 1 && room.roomLayout[rowIndex][colIndex + 1] != '#')
			{
				currentNode->neighborsDist.emplace(roomNodeGrid[rowIndex][colIndex + 1], 1);
			}
		}
	}

	const std::array<Tile, 4> entrancesCoordinates{
		Tile{ roomSize / 2ULL, 0ULL },
		Tile{ roomSize - 1ULL, roomSize / 2ULL },
		Tile{ roomSize / 2ULL, roomSize - 1ULL },
		Tile{ 0ULL, roomSize / 2ULL }
	};

	for (int dir{ 0 }; dir < 4; ++dir)
	{
		Tile const& entranceCoord = entrancesCoordinates[dir];
		RoomTileNode* entranceNode = roomNodeGrid[entranceCoord.y][entranceCoord.x];
		entranceNode->isEntrance = true;
		entranceNode->entranceSide = static_cast<Utilities::Direction>(dir);
	}

	room.reduceRoomNodesAtLevel(0);

	return room;
}

void Day12::resolveRoomDepthLevel(Room& room, int level) const
{
	auto& nodesAtLevel = room.nestedLevelNodes[level];

	const size_t subLevelDeployedSize{ static_cast<size_t>(std::round(std::pow(roomSize, level))) };
	const size_t currentDeployedSizeMinusOne{ static_cast<size_t>(std::round(std::pow(roomSize, level + 1))) - 1 };

	// First, create all the RoomTileNodes flat for this room depth by copying and assmebling the RoomTileNodes from the nested rooms
	
	// Keep track of the copied nodes indexed over their coordinates, so we can link them together later
	std::unordered_map<Tile, RoomTileNode*> copiedNodesCache;
	copiedNodesCache.reserve(4ULL * roomSize * roomSize * level); // Estimating 4 nodes per room tile per level

	// First pass, copy all the RoomTileNodes from the nested rooms into the roomTileNodesGraph
	for (size_t rowIndex{ 0 }; rowIndex < roomSize; ++rowIndex)
	{
		for (size_t colIndex{ 0 }; colIndex < roomSize; ++colIndex)
		{
			// Get a ref over the nested room for this tile
			char nestedRoomIdentifier = room.templateLayout[rowIndex][colIndex];
			Room const& nestedRoom = rooms.at(nestedRoomIdentifier);
			auto const& nestedRoomNodes = nestedRoom.nestedLevelNodes[level - 1];

			const Tile nestedRoomTLCoords{ colIndex * subLevelDeployedSize, rowIndex * subLevelDeployedSize };

			for (auto const& nestedRoomNode : nestedRoomNodes)
			{
				// Create a new RoomTileNode for this entrance node, and add it to the roomTileNodesGraph
				RoomTileNode* newNode = nodesAtLevel.emplace(std::make_unique<RoomTileNode>(nestedRoomTLCoords + nestedRoomNode->coordinates)).first->get();
				newNode->entranceSide = nestedRoomNode->entranceSide;
				copiedNodesCache.try_emplace(newNode->coordinates, newNode);
			}

			// Now the nodes have been copied, we can link the entrances together based on the original room
			for (auto const& nestedRoomNode : nestedRoomNodes)
			{
				RoomTileNode* copiedNode{ copiedNodesCache.at(nestedRoomTLCoords + nestedRoomNode->coordinates) };
				for (auto const& [neighborNode, distance] : nestedRoomNode->neighborsDist)
				{
					RoomTileNode* copiedNeighborNode{ copiedNodesCache.at(nestedRoomTLCoords + neighborNode->coordinates) };
					copiedNode->neighborsDist.emplace(copiedNeighborNode, distance);
				}
			}
		}
	}

	// Second pass, link all the RoomTileNodes from the nested rooms together. Mark the entrances at the same time
	for (auto const& [coords, node] : copiedNodesCache)
	{
		// Check if the node is at the edge of the room, and if so, mark it as an entrance
		if (coords.x == 0 || coords.x == currentDeployedSizeMinusOne || coords.y == 0 || coords.y == currentDeployedSizeMinusOne)
		{
			node->isEntrance = true;
		}

		// Else, link it to its neighbor if it exists
		else
		{
			Tile neighborCoords{ coords };
			switch (node->entranceSide)
			{
			using enum Utilities::Direction;
			case left:
				neighborCoords.x -= 1;
				break;
			case right:
				neighborCoords.x += 1;
				break;
			case up:
				neighborCoords.y -= 1;
				break;
			case down:
				neighborCoords.y += 1;
				break;
			default:
				break;
			}

			if (auto neighborIt{ copiedNodesCache.find(neighborCoords) }; neighborIt != copiedNodesCache.end())
			{
				// Only link one way, the other way will be linked when the neighbor is processed
				RoomTileNode* neighborNode = neighborIt->second;
				node->neighborsDist.emplace(neighborNode, 1);
			}
		}
	}

	// Now the graph is built, we can reduce it
	room.reduceRoomNodesAtLevel(level);
}
