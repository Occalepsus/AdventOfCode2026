#include "Day12.h"

#include "DayFactory.h"
#include "Utilities.h"

#include <utility>
#include <algorithm>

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

				if (neighborNode && otherNeighborNode)
				{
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
	size_t roomIndex{ 0 };

	while (roomIndex < inputLines.size())
	{
		Room room = extractRoomFromInput(roomIndex);
		roomIndex += 5ULL + 2ULL * room.roomSize;

		rooms.try_emplace(room.roomIdentifier, std::move(room));
	}
}

size_t Day12::part1()
{
	constexpr size_t expansionsToDo{ 9 };
	const size_t roomSizeAtMaxDepth{ static_cast<size_t>(std::round(std::pow(rooms.at('T').roomSize, expansionsToDo + 1))) };

	for (int depthLevel{ 1 }; depthLevel < expansionsToDo; ++depthLevel)
	{
		for (auto& [roomIdentifier, room] : rooms)
		{
			resolveRoomDepthLevel(room, depthLevel);
		}
	}
	
	Room& roomT{ rooms.at('T') };
	
	resolveRoomDepthLevel(roomT, expansionsToDo);

	for (const RoomTileNode* leftRoomEntrance : roomT.nestedRoomEntrances[expansionsToDo][std::to_underlying(Utilities::Direction::left)])
	{
		if (!leftRoomEntrance)
		{
			continue;
		}

		for (const auto& [neighbor, distance] : leftRoomEntrance->neighborsDist)
		{
			if (neighbor->coordinates.x == roomSizeAtMaxDepth - 1)
			{
				return distance;
			}
		}
	}

	size_t res{ 0 };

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
	room.roomSize = static_cast<int>(inputLines[startIndex + 2].size());

	// Create the RoomTileNodes for the room layout and link them together based on the room layout
	auto& roomTileNodes = room.nestedLevelNodes[0];
	auto& roomEntrances = room.nestedRoomEntrances[0];

	// This is a grid of RoomTileNodes that will be used to link the RoomTileNodes together based on the room layout
	std::vector<std::vector<RoomTileNode*>> roomNodeGrid{};

	for (int rowIndex{ 0 }; rowIndex < room.roomSize; ++rowIndex)
	{
		std::string const& templateRow = inputLines[startIndex + 2 + rowIndex];
		room.templateLayout.emplace_back(templateRow.begin(), templateRow.end());

		std::string const& layoutRow = inputLines[startIndex + 2 + room.roomSize + 1 + rowIndex];
		room.roomLayout.emplace_back(layoutRow.begin(), layoutRow.end());

		roomNodeGrid.emplace_back();

		for (int colIndex{ 0 }; colIndex < room.roomSize; ++colIndex)
		{
			RoomTileNode* roomTileNode = roomTileNodes.emplace(std::make_unique<RoomTileNode>(Tile{ colIndex, rowIndex })).first->get();
			roomNodeGrid.back().emplace_back(roomTileNode);
		}
	}

	for (int rowIndex{ 0 }; rowIndex < room.roomSize; ++rowIndex)
	{
		for (int colIndex{ 0 }; colIndex < room.roomSize; ++colIndex)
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
			if (rowIndex < room.roomSize - 1 && room.roomLayout[rowIndex + 1][colIndex] != '#')
			{
				currentNode->neighborsDist.emplace(roomNodeGrid[rowIndex + 1][colIndex], 1);
			}
			if (colIndex > 0 && room.roomLayout[rowIndex][colIndex - 1] != '#')
			{
				currentNode->neighborsDist.emplace(roomNodeGrid[rowIndex][colIndex - 1], 1);
			}
			if (colIndex < room.roomSize - 1 && room.roomLayout[rowIndex][colIndex + 1] != '#')
			{
				currentNode->neighborsDist.emplace(roomNodeGrid[rowIndex][colIndex + 1], 1);
			}
		}
	}

	const std::array<Tile, 4> entrancesCoordinates{
		Tile{ room.roomSize / 2, 0 },
		Tile{ room.roomSize - 1, room.roomSize / 2 },
		Tile{ room.roomSize / 2, room.roomSize - 1 },
		Tile{ 0, room.roomSize / 2 }
	};

	for (int dir{ 0 }; dir < 4; ++dir)
	{
		Tile const& entranceCoord = entrancesCoordinates[dir];
		RoomTileNode* entranceNode = roomNodeGrid[entranceCoord.y][entranceCoord.x];
		entranceNode->isEntrance = true;
		roomEntrances[dir] = { entranceNode };
	}

	room.reduceRoomNodesAtLevel(0);

	return room;
}

void Day12::resolveRoomDepthLevel(Room& room, int level) const
{
	auto& nodesAtLevel = room.nestedLevelNodes[level];
	auto& entrancesAtLevel = room.nestedRoomEntrances[level];

	const size_t subLevelSizeEntrancesCount{ static_cast<size_t>(std::round(std::pow(room.roomSize, level - 1))) };
	const size_t subLevelDeployedSize{ static_cast<size_t>(std::round(std::pow(room.roomSize, level))) };

	// First, create all the RoomTileNodes flat for this room depth by copying and assmebling the RoomTileNodes from the nested rooms
	
	// Vector (rows) of vector (cols) of array (sides) of vector (RoomTileNodes on this side)
	// This will be used to link the RoomTileNodes together to form a graph of the room at this depth level
	std::vector<std::vector<std::array<std::vector<RoomTileNode*>, 4>>> roomTilesNodeGraph{};

	// First pass, copy all the RoomTileNodes from the nested rooms into the roomTileNodesGraph
	for (int rowIndex{ 0 }; rowIndex < room.roomSize; ++rowIndex)
	{
		auto& rowVector = roomTilesNodeGraph.emplace_back();
		for (int colIndex{ 0 }; colIndex < room.roomSize; ++colIndex)
		{
			char nestedRoomIdentifier = room.templateLayout[rowIndex][colIndex];
			Room const& nestedRoom = rooms.at(nestedRoomIdentifier);

			auto& copiedEntrancesBySide = rowVector.emplace_back();

			const Tile nestedRoomTLCoords{ static_cast<int>(colIndex * subLevelDeployedSize), static_cast<int>(rowIndex * subLevelDeployedSize) };

			for (int sideIndex{ 0 }; sideIndex < 4; ++sideIndex)
			{
				std::vector<RoomTileNode*> const& nestedEntrancesOnSide = nestedRoom.nestedRoomEntrances[level - 1][sideIndex];
				for (auto const& nestedRoomEntranceNode : nestedEntrancesOnSide)
				{
					// Add this entrance only if it has neighbors, otherwise it is a dead end and we don't need to copy it
					if (nestedRoomEntranceNode && !nestedRoomEntranceNode->neighborsDist.empty())
					{
						// Create a new RoomTileNode for this entrance node, and add it to the roomTileNodesGraph
						auto const& [newNodeIt, _] = nodesAtLevel.emplace(std::make_unique<RoomTileNode>(nestedRoomTLCoords + nestedRoomEntranceNode->coordinates));
						copiedEntrancesBySide[sideIndex].emplace_back(newNodeIt->get());
					}
					else
					{
						copiedEntrancesBySide[sideIndex].emplace_back(nullptr);
					}
				}
			}

			// Now the nodes have been copied, we can link the entrances together based on the original room
			for (int sideIndex{ 0 }; sideIndex < 4; ++sideIndex)
			{
				for (int i{ 0 }; i < copiedEntrancesBySide[sideIndex].size(); ++i)
				{
					const RoomTileNode* originNode = nestedRoom.nestedRoomEntrances[level - 1][sideIndex][i];
					if (!originNode)
					{
						continue;
					}

					RoomTileNode* copiedNode = copiedEntrancesBySide[sideIndex][i];
					for (auto const& [neighborNode, distance] : originNode->neighborsDist)
					{
						// Use the coordinates of the neighbor in the origin room to find the corresponding copied node in the roomTileNodesGraph
						Utilities::Direction side{ Utilities::Direction::up };
						size_t neighborEntranceIndex{ 0 };

						if (neighborNode->coordinates.x == 0)
						{
							side = Utilities::Direction::left;
							neighborEntranceIndex = neighborNode->coordinates.y / nestedRoom.roomSize;
						}
						else if (neighborNode->coordinates.x == subLevelDeployedSize - 1)
						{
							side = Utilities::Direction::right;
							neighborEntranceIndex = neighborNode->coordinates.y / nestedRoom.roomSize;
						}
						else if (neighborNode->coordinates.y == subLevelDeployedSize - 1)
						{
							side = Utilities::Direction::down;
							neighborEntranceIndex = neighborNode->coordinates.x / nestedRoom.roomSize;
						}
						else
						{
							neighborEntranceIndex = neighborNode->coordinates.x / nestedRoom.roomSize;
						}

						copiedNode->neighborsDist.emplace(copiedEntrancesBySide[std::to_underlying(side)][neighborEntranceIndex], distance);
					}
				}
			}
		}
	}

	// Second pass, link all the RoomTileNodes from the nested rooms together using the roomTilesNodeGraph
	for (int rowIndex{ 0 }; rowIndex < room.roomSize; ++rowIndex)
	{
		for (int colIndex{ 0 }; colIndex < room.roomSize; ++colIndex)
		{
			for (int entranceIndex{ 0 }; entranceIndex < subLevelSizeEntrancesCount; ++entranceIndex)
			{
				RoomTileNode* leftNode = roomTilesNodeGraph[rowIndex][colIndex][std::to_underlying(Utilities::Direction::right)][entranceIndex];
				RoomTileNode* rightNode = colIndex + 1 < room.roomSize
					? roomTilesNodeGraph[rowIndex][colIndex + 1][std::to_underlying(Utilities::Direction::left)][entranceIndex]
					: nullptr;

				if (leftNode && rightNode)
				{
					leftNode->neighborsDist.emplace(rightNode, 1);
					rightNode->neighborsDist.emplace(leftNode, 1);
				}

				RoomTileNode* topNode = roomTilesNodeGraph[rowIndex][colIndex][std::to_underlying(Utilities::Direction::down)][entranceIndex];
				RoomTileNode* bottomNode = rowIndex + 1 < room.roomSize
					? roomTilesNodeGraph[rowIndex + 1][colIndex][std::to_underlying(Utilities::Direction::up)][entranceIndex]
					: nullptr;

				if (topNode && bottomNode)
				{
					topNode->neighborsDist.emplace(bottomNode, 1);
					bottomNode->neighborsDist.emplace(topNode, 1);
				}
			}
		}
	}

	// Mark all the entrance nodes in the roomTileNodesGraph as entrances and add them to the roomEntrancesAtLevel
	for (int tileIndex{ 0 }; tileIndex < room.roomSize; ++tileIndex)
	{
		for (int entranceIndex{ 0 }; entranceIndex < subLevelSizeEntrancesCount; ++entranceIndex)
		{
			RoomTileNode* topEntranceNode = roomTilesNodeGraph[0][tileIndex][0][entranceIndex];
			RoomTileNode* downEntranceNode = roomTilesNodeGraph[room.roomSize - 1][tileIndex][2][entranceIndex];
			RoomTileNode* leftEntranceNode = roomTilesNodeGraph[tileIndex][0][3][entranceIndex];
			RoomTileNode* rightEntranceNode = roomTilesNodeGraph[tileIndex][room.roomSize - 1][1][entranceIndex];

			if (topEntranceNode) topEntranceNode->isEntrance = true;
			if (downEntranceNode) downEntranceNode->isEntrance = true;
			if (leftEntranceNode) leftEntranceNode->isEntrance = true;
			if (rightEntranceNode) rightEntranceNode->isEntrance = true;

			entrancesAtLevel[std::to_underlying(Utilities::Direction::up)].emplace_back(topEntranceNode);
			entrancesAtLevel[std::to_underlying(Utilities::Direction::down)].emplace_back(downEntranceNode);
			entrancesAtLevel[std::to_underlying(Utilities::Direction::left)].emplace_back(leftEntranceNode);
			entrancesAtLevel[std::to_underlying(Utilities::Direction::right)].emplace_back(rightEntranceNode);
		}
	}

	// Now the graph is built, we can reduce it
	room.reduceRoomNodesAtLevel(level);
}
