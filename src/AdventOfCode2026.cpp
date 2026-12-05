#include <iostream>
#include <string>

#include "Utilities.h"
#include "DayFactory.h"

int main(int argc, char* argv[])
{
	int dayNumber{ 1 };

	if (argc > 1)
	{
		dayNumber = std::atoi(argv[1]);
	}

	if (std::unique_ptr<DayInterface> day{ DayFactory::get().createDay(dayNumber) };
		day)
	{
		// Fetch input from URL unless the second argument is 'p' (for prompt)
		day->fetchInput(!(argc > 2 && argv[2][0] == 'p'));

		day->commonInit();

		size_t res1{ day->part1() };
		std::cout << "Day" << dayNumber << ", part 1 result: " << res1 << "\n";

		size_t res2{ day->part2() };
		std::cout << "Day" << dayNumber << ", part 2 result: " << res2 << "\n";
	}
	else
	{
		std::cout << "Day" << dayNumber << " is not implemented yet.\n";
	}

	return 0;
}