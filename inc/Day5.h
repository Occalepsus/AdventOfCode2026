#pragma once

#include "DayInterface.h"

#include <functional>
#include <string>
#include <vector>

struct Microwave;

class Day5 : public DayInterface
{
public:
	Day5();

	~Day5() override = default;

	void commonInit() override;

	size_t part1() override;

	size_t part2() override;

private:
	static bool registered;

	// Represents an operation that can be applied to the Microwave
	struct Operation
	{
		// This is used to identify the operation and help with debugging
		std::string name;
		std::function<void(Microwave&)> apply;

		Operation(std::string operationName, std::function<void(Microwave&)> operation)
			: name(std::move(operationName)), apply(std::move(operation))
		{}
	};

	std::vector<Operation> operations;

	void extractOperations(std::string_view const& input);
};
