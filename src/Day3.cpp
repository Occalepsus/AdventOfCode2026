#include "Day3.h"

#include "DayFactory.h"

bool Day3::registered = []() {
	DayFactory::get().registerDay(3, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day3>();
		});
	return true;
}();

Day3::Day3()
	: DayInterface(3)
{}

size_t Day3::part1()
{
	size_t res{ 0 };

	for (size_t row{ 0 }; row + 1 < inputLines.size(); ++row)
	{
		for (int col{0}; col < inputLines[row].size(); ++col)
		{
			if (inputLines[row][col] == '#')
			{
				for (int discoverCol{ col + 1 }; discoverCol < inputLines[row].size() && discoverCol + row < inputLines.size() + col; ++discoverCol) // <=> discoverCol - col < size - row
				{
					if (inputLines[row][discoverCol] == '#')
					{
						int squareSize{ discoverCol - col };

						if (inputLines[row + squareSize][col] == '#'
							&& inputLines[row + squareSize][discoverCol] == '#')
						{
							++res;
						}
					}
				}
			}
		}
	}

	return res;
}

/*		col
		 |
	 --a- -b
row-|....#..|
	b.......|
	 #......a
	|.......|
	a......#
	|.......b
	|..#....|
	 -b --a-
*/

size_t Day3::part2()
{
	size_t res{ 0 };

	for (size_t row{ 0 }; row + 1 < inputLines.size(); ++row)
	{
		for (size_t col{ 0 }; col < inputLines[row].size(); ++col)
		{
			if (inputLines[row][col] == '#')
			{
				// The two for loops checks for bounds, cf. the illustration above
				for (size_t a{ 0 }; row + a + 1 < inputLines.size() && a <= col; ++a)
				{
					for (size_t b{ 1 }; col + b < inputLines[row].size() && row + a + b < inputLines.size(); ++b)
					{
						if (inputLines[row + a][col + b] == '#'
							&& inputLines[row + b][col - a] == '#'
							&& inputLines[row + a + b][col - a + b] == '#') // ok: 0 <= a <= col && 0 <= col + b < size
						{
							++res;
						}
					}
				}
			}
		}
	}

	return res;
}
