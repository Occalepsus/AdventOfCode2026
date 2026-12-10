#include "Day9.h"

#include "DayFactory.h"

#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <stack>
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

	bool reachUnknownTileAtEdgeOfTheCircuit(std::vector<std::string> const& motherboard, size_t& row, size_t& col)
	{
		size_t startRow{ row };
		size_t startCol{ col };
		char dir{ 0 }; // The direction of the last move, same as the index in the TileConnections array
		do
		{
			switch (motherboard[row][col])
			{
			case '|':
			case '-':
				break;
			case 'F':
				dir = (dir + 3) % 4;
				break;
			case '7':
			case 'L':
				dir = (dir + 2) % 4;
				break;
			case 'J':
				dir = (dir + 1) % 4;
				break;
			case '.':
				return true; // Does not loop
			default:
				break;
			}

			switch (dir)
			{
			case 0: // left
				--col;
				break;
			case 1: // right
				++col;
				break;
			case 2: // top
				--row;
				break;
			case 3: // bottom
				++row;
				break;
			default:
				break;
			}
		}
		while (row != startRow || col != startCol);

		return false;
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

	//printMotherboard();

	return computeMotherboardScore(recontructedMotherboard);
}

size_t Day9::part2()
{

	return 0;
}

char Day9::tryMatchTile(size_t row, size_t col)
{
	using enum Day9::Connection;
	using enum Day9::Direction;
	TileConnections connections
	{
		col > 0 ? charConnectionMap.at(recontructedMotherboard[row][col - 1])[std::to_underlying(right)] : blocked,
		col < recontructedMotherboard.size() - 1 ? charConnectionMap.at(recontructedMotherboard[row][col + 1])[std::to_underlying(left)] : blocked,
		row > 0 ? charConnectionMap.at(recontructedMotherboard[row - 1][col])[std::to_underlying(bottom)] : blocked,
		row < recontructedMotherboard[row].size() - 1 ? charConnectionMap.at(recontructedMotherboard[row + 1][col])[std::to_underlying(top)] : blocked
	};

	for (auto const& [c, conn] : charConnectionMap)
	{
		if (c == '#' || c == '.')
		{
			continue;
		}

		char obstructionsCount{ 0 };
		for (size_t i{ 0 }; i < connections.size(); ++i)
		{
			if (connections[i] == blocked && conn[i] == blocked)
			{
				++obstructionsCount;
			}
		}
		if (obstructionsCount == 2)
		{
			return c;
		}

		char connectionsCount{ 0 };
		for (size_t i{ 0 }; i < connections.size(); ++i)
		{
			if (connections[i] == connected && conn[i] == connected)
			{
				++connectionsCount;
			}
		}
		if (connectionsCount == 2)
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