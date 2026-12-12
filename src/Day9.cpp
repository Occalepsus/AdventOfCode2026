#include "Day9.h"

#include "DayFactory.h"

#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <stack>
#include <stdexcept>
#include <utility>

namespace
{
	const std::unordered_map<char, Day9::TileConnections> charConnectionMap
	{
		{ '#', Day9::TileConnections{ Day9::Connection::blocked, Day9::Connection::blocked, Day9::Connection::blocked, Day9::Connection::blocked } },
		{ '|', Day9::TileConnections{ Day9::Connection::blocked, Day9::Connection::blocked, Day9::Connection::connected, Day9::Connection::connected } },
		{ '-', Day9::TileConnections{ Day9::Connection::connected, Day9::Connection::connected, Day9::Connection::blocked, Day9::Connection::blocked } },
		{ 'F', Day9::TileConnections{ Day9::Connection::blocked, Day9::Connection::connected, Day9::Connection::blocked, Day9::Connection::connected } },
		{ '7', Day9::TileConnections{ Day9::Connection::connected, Day9::Connection::blocked, Day9::Connection::blocked, Day9::Connection::connected } },
		{ 'L', Day9::TileConnections{ Day9::Connection::blocked, Day9::Connection::connected, Day9::Connection::connected, Day9::Connection::blocked } },
		{ 'J', Day9::TileConnections{ Day9::Connection::connected, Day9::Connection::blocked, Day9::Connection::connected, Day9::Connection::blocked } },
		{ '.', Day9::TileConnections{ Day9::Connection::unknown, Day9::Connection::unknown, Day9::Connection::unknown, Day9::Connection::unknown } }
	};

	void replaceConnection(Day9::Connection& connection, Day9::Connection newConnection)
	{
		if (connection == Day9::Connection::unknown)
		{
			connection = newConnection;
		}
	}

	char getCharFromDirections(Day9::Direction from, Day9::Direction to)
	{
		using enum Day9::Direction;
		switch (from)
		{
		case left:
			switch (to)
			{
			case up: return 'L';
			case down: return 'F';
			case left: return '-';
			default: return '.';
			}
		case right:
			switch (to)
			{
			case up: return 'J';
			case down: return '7';
			case right: return '-';
			default: return '.';
			}
		case up:
			switch (to)
			{
			case left: return '7';
			case right: return 'F';
			case up: return '|';
			default: return '.';
			}
		case down:
			switch (to)
			{
			case left: return 'J';
			case right: return 'L';
			case down: return '|';
			default: return '.';
			}
		default:
			return '.';
		}
	}

	Day9::Direction reachUnknownTileAtEdgeOfTheCircuit(std::vector<std::string> const& motherboard, size_t& row, size_t& col, int& length)
	{
		size_t startRow{ row };
		size_t startCol{ col };
		Day9::Direction dir{ Day9::Direction::up }; // The direction of the last move, same as the index in the TileConnections array
		do
		{
			switch (motherboard[row][col])
			{
			case '|':
			case '-':
				break;
			case 'F':
				dir = static_cast<Day9::Direction>((std::to_underlying(dir) + 3) % 4);
				break;
			case '7':
			case 'L':
				dir = static_cast<Day9::Direction>((std::to_underlying(dir) + 2) % 4);
				break;
			case 'J':
				dir = static_cast<Day9::Direction>((std::to_underlying(dir) + 1) % 4);
				break;
			case '.':
				return dir; // Does not loop
			default:
				break;
			}

			switch (dir)
			{
			case Day9::Direction::left:
				--col;
				break;
			case Day9::Direction::right:
				++col;
				break;
			case Day9::Direction::up:
				--row;
				break;
			case Day9::Direction::down:
				++row;
				break;
			default:
				break;
			}
			++length;
		}
		while (row != startRow || col != startCol);

		return Day9::Direction::looping; // Loops, no unknown tile found
	}

	int64_t computeMotherboardScore(const std::vector<std::string>& motherboard)
	{
		int64_t motherboardScore{ 0 };
		for (int row{ 0 }; row < motherboard.size(); ++row)
		{
			for (int col{ 0 }; col < motherboard[row].size(); ++col)
			{
				int64_t score{ 0 };
				int64_t multiplier{ 1LL + row + col * 1000LL };
				switch (motherboard[row][col])
				{
				case '|':
					score = 2;
					break;
				case '-':
					score = 3;
					break;
				case 'F':
					score = 5;
					break;
				case '7':
					score = 7;
					break;
				case 'L':
					score = 11;
					break;
				case 'J':
					score = 13;
					break;
				default:
					break;
				}
				motherboardScore += score * multiplier;
			}
		}
		return motherboardScore;
	}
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
}

size_t Day9::part1()
{
	recontructedMotherboard = inputLines;

	int updatedCount{ 1 };
	while (updatedCount > 0)
	{
		updatedCount = simpleMdbReconstruct();
		std::cout << "Updated " << updatedCount << " tiles\n";
	}

	printMotherboard();

	return computeMotherboardScore(recontructedMotherboard);
}

size_t Day9::part2()
{
	// Use the same recontructedMotherboard from part1(), get the number of unknown tiles
	size_t startRow{ 0 };
	size_t startCol{ 0 };
	int unknownCount{ 0 };
	int tileCount{ 0 };
	for (size_t row{ 0 }; row < recontructedMotherboard.size(); ++row)
	{
		for (size_t col{ 0 }; col < recontructedMotherboard[row].size(); ++col)
		{
			char tile{ recontructedMotherboard[row][col] };
			if (tile == '.')
			{
				++unknownCount;
			}
			if (tile != '#')
			{
				++tileCount;
			}

			// Check the start location if not yet found, we want to use a 'F' tile as the start location
			if (recontructedMotherboard[startRow][startCol] == '#'
				&& tile == 'F')
			{
				startRow = row;
				startCol = col;
			}
		}
	}

	std::stack<UnsureInsertion> unsureInsertions;
	std::stack<std::pair<int, std::vector<std::string>>> motherboardSnapshots; // First is the unknownCount, second is the motherboard snapshot

	Direction directionHint{ Direction::right }; // This variable is used to keep track of the new direction to use when we pop from the unsureInsertions stack and try another unsure insertion

	while (true)
	{
		//printMotherboard();
		std::cout << "Unknown tiles left: " << unknownCount << "\n";

		// First, find a tile that is unknown at the edge of the circuit
		size_t row{ startRow };
		size_t col{ startCol };
		int length{ 0 };
		Direction incomingDirection{ reachUnknownTileAtEdgeOfTheCircuit(recontructedMotherboard, row, col, length) };

		if (length == tileCount)
		{
			break;
		}

		// Unstack the unsureInsertions 
		auto backtrack = [&]()
		{
			while (!unsureInsertions.empty())
			{
				UnsureInsertion lastInsertion{ unsureInsertions.top() };
				unsureInsertions.pop();

				recontructedMotherboard = motherboardSnapshots.top().second;
				unknownCount = motherboardSnapshots.top().first;
				row = lastInsertion.row;
				col = lastInsertion.col;
				incomingDirection = lastInsertion.incomingDirection;
				directionHint = static_cast<Direction>((std::to_underlying(lastInsertion.triedDirection) + 1) % 4);
				if (directionHint != incomingDirection)
				{
					return;
				}
				motherboardSnapshots.pop();
			}
			throw std::runtime_error("Unable to reconstruct the motherboard: no valid circuit found");
		};

		// A premature loop requires revisiting an earlier insertion.
		if (incomingDirection == Direction::looping)
		{
			backtrack();
		}
		else
		{
			// The current tile is unsure and it's the first time we try it, take a snapshot of the motherboard and push it to the stack
			motherboardSnapshots.emplace(unknownCount, recontructedMotherboard);
			directionHint = incomingDirection;
		}

		// Search for a valid tile to insert at the edge of the circuit, if none is found, pop the last snapshot from the stack and continue
		bool isValidInsertion{ false };
		while (!isValidInsertion)
		{
			// Using the incomingDirection and directionHint, get the tile to test, if it's not a valid tile, try another direction
			if (char tileToTest{ getCharFromDirections(incomingDirection, directionHint) };
				tileToTest != '.')
			{
				TileConnections currentConnections
				{
					col > 0 ? charConnectionMap.at(recontructedMotherboard[row][col - 1])[std::to_underlying(Direction::right)] : Connection::blocked,
					col < recontructedMotherboard.size() - 1 ? charConnectionMap.at(recontructedMotherboard[row][col + 1])[std::to_underlying(Direction::left)] : Connection::blocked,
					row > 0 ? charConnectionMap.at(recontructedMotherboard[row - 1][col])[std::to_underlying(Direction::down)] : Connection::blocked,
					row < recontructedMotherboard[row].size() - 1 ? charConnectionMap.at(recontructedMotherboard[row + 1][col])[std::to_underlying(Direction::up)] : Connection::blocked
				};
				TileConnections tileConnections{ charConnectionMap.at(tileToTest) };

				isValidInsertion = true;
				for (size_t i{ 0 }; i < currentConnections.size(); ++i)
				{
					if (currentConnections[i] != Connection::unknown && currentConnections[i] != Connection::unknown
						&& currentConnections[i] != tileConnections[i])
					{
						isValidInsertion = false;
						break;
					}
				}
			}
			if (!isValidInsertion)
			{
				directionHint = static_cast<Direction>((std::to_underlying(directionHint) + 1) % 4);

				// All directions at this tile are exhausted; revisit an earlier insertion.
				if (directionHint == incomingDirection)
				{
					motherboardSnapshots.pop();
					backtrack();
				}
			}
		}

		if (isValidInsertion)
		{
			unsureInsertions.emplace(row, col, incomingDirection, directionHint);
			recontructedMotherboard[row][col] = getCharFromDirections(incomingDirection, directionHint);
			--unknownCount;

			// End of insertion, try reconstruct the motherboard again
			unknownCount -= simpleMdbReconstruct();
		}
	}

	printMotherboard();

	return computeMotherboardScore(recontructedMotherboard);
}

char Day9::tryMatchTile(size_t row, size_t col)
{
	using enum Day9::Connection;
	using enum Day9::Direction;
	TileConnections connections
	{
		col > 0 ? charConnectionMap.at(recontructedMotherboard[row][col - 1])[std::to_underlying(right)] : blocked,
		col < recontructedMotherboard.size() - 1 ? charConnectionMap.at(recontructedMotherboard[row][col + 1])[std::to_underlying(left)] : blocked,
		row > 0 ? charConnectionMap.at(recontructedMotherboard[row - 1][col])[std::to_underlying(down)] : blocked,
		row < recontructedMotherboard[row].size() - 1 ? charConnectionMap.at(recontructedMotherboard[row + 1][col])[std::to_underlying(up)] : blocked
	};

	for (auto const& [c, conn] : charConnectionMap)
	{
		if (c == '#' || c == '.')
		{
			continue;
		}

		bool isValid{ true };
		char obstructionsCount{ 0 };
		char connectionsCount{ 0 };
		for (size_t i{ 0 }; i < connections.size(); ++i)
		{
			// Case if the caracter does not match (impossible insertion)
			if (connections[i] != unknown && conn[i] != unknown && connections[i] != conn[i])
			{
				isValid = false;
				break;
			}

			if (connections[i] == blocked && conn[i] == blocked)
			{
				++obstructionsCount;
			}

			if (connections[i] == connected && conn[i] == connected)
			{
				++connectionsCount;
			}
		}
		if (isValid && (obstructionsCount == 2 || connectionsCount == 2))
		{
			return c;
		}
	}
	return '.';
}

int Day9::simpleMdbReconstruct()
{
	int updatedCount{ 0 };
	for (size_t row{ 0 }; row < inputLines.size(); ++row)
	{
		for (size_t col{ 0 }; col < inputLines[row].size(); ++col)
		{
			if (recontructedMotherboard[row][col] != '.')
			{
				continue;
			}

			char c{ tryMatchTile(row, col) };
			if (c != '.')
			{
				recontructedMotherboard[row][col] = c;
				++updatedCount;
			}
		}
	}
	return updatedCount;
}

void Day9::printMotherboard()
{
	for (const auto& row : recontructedMotherboard)
	{
		std::cout << row << "\n";
	}
}





/*


0123456789
F7F-7F7F-7
|||FJ||L7|
||||FJL-J|
|LJLJF---J
L--7#L---7
F--JF-7F7|
|F7#L7||||
|||F7|LJLJ
|||||L---7
LJLJL----J


F7F7
|..|
||||
|..|
L..J

*/

