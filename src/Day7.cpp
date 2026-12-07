#ifdef AOC_USE_EIGEN

#include "Day7.h"

#include "DayFactory.h"

#include <iostream>
#include <vector>

bool Day7::registered = []() {
	DayFactory::get().registerDay(7, []() -> std::unique_ptr<DayInterface> {
		return std::make_unique<Day7>();
		});
	return true;
}();

Day7::Day7()
	: DayInterface(7)
{}

void Day7::commonInit()
{
	const size_t symbolIsSize{ std::string(" is ").length() };
	const size_t symbolAtSize{ std::string("at ").length() };
	const size_t symbolBetweenSize{ std::string("between ").length() };
	const size_t symbolAndSize{ std::string(" and ").length() };
	const size_t symbolFromSize{ std::string(" from ").length() };

	keyPoints.clear();
	nextKeyPointIndex = 0;
	std::vector<Eigen::Triplet<double>> coefficients;
	coefficients.reserve(inputLines.size() * 6);
	int currentIndex{ 0 };

	rightHandSide = Eigen::VectorXd::Zero(inputLines.size() * 2);

	for (auto const& line : inputLines)
	{
		const size_t keyNameEndPos{ line.find(' ') };
		const size_t keyTypeChar{ keyNameEndPos + symbolIsSize };

		const std::string keyName{ line.substr(0, keyNameEndPos) };

		// Get or create the key point and set its name
		KeyPoint* keyPoint{ getOrEmplaceKeyPoint(keyName) };

		switch (line[keyTypeChar])
		{
		case 'a': // "... is at ..."
		{
			const size_t separatorPos{ line.find(',', keyTypeChar + symbolAtSize) };
			keyPoint->position.x = std::stoi(line.substr(keyTypeChar + symbolAtSize, separatorPos - (keyTypeChar + symbolAtSize)));
			keyPoint->position.y = std::stoi(line.substr(separatorPos + 1));

			keyPoint->resolution = KeyPointResolution::Resolved;
			break;
		}
		case 'b': // "... is between ..."
		{
			const size_t firstKeyNameEndPos{ line.find(' ', keyTypeChar + symbolBetweenSize) };
			const std::string firstKeyName{ line.substr(keyTypeChar + symbolBetweenSize, firstKeyNameEndPos - (keyTypeChar + symbolBetweenSize)) };
			const std::string secondKeyName{ line.substr(firstKeyNameEndPos + symbolAndSize) };
			keyPoint->relativeToA = getOrEmplaceKeyPoint(firstKeyName);
			keyPoint->relativeToB = getOrEmplaceKeyPoint(secondKeyName);

			keyPoint->resolution = KeyPointResolution::BetweenOther;
			break;
		}
		case '+': // "... is + ... from ..."
		case '-': // "... is - ... from ..."
		{
			const size_t separatorPos{ line.find(',', keyTypeChar + 2) }; // + or - and at least one digit
			const size_t coordinatesEndPos{ line.find(' ', separatorPos) };
			keyPoint->relativeToPoint.x = std::stoi(line.substr(keyTypeChar, separatorPos - keyTypeChar));
			keyPoint->relativeToPoint.y = std::stoi(line.substr(separatorPos + 1, coordinatesEndPos - (separatorPos + 1)));

			keyPoint->relativeToA = getOrEmplaceKeyPoint(line.substr(coordinatesEndPos + symbolFromSize));

			keyPoint->resolution = KeyPointResolution::RelativeToOther;
			break;
		}
		// Should not happen for valid input, but just in case
		default:
			keyPoint->resolution = KeyPointResolution::Unknown;
			break;
		}

		switch (keyPoint->resolution)
		{
		case KeyPointResolution::Resolved:
			coefficients.emplace_back(currentIndex * 2, keyPoint->index * 2, 1.0);
			coefficients.emplace_back(currentIndex * 2 + 1, keyPoint->index * 2 + 1, 1.0);
			rightHandSide[currentIndex * 2] = keyPoint->position.x;
			rightHandSide[currentIndex * 2 + 1] = keyPoint->position.y;
			break;
		case KeyPointResolution::BetweenOther:
			if (keyPoint->relativeToA != nullptr && keyPoint->relativeToB != nullptr)
			{
				coefficients.emplace_back(currentIndex * 2, keyPoint->index * 2, -2.0);
				coefficients.emplace_back(currentIndex * 2, keyPoint->relativeToA->index * 2, 1.0);
				coefficients.emplace_back(currentIndex * 2, keyPoint->relativeToB->index * 2, 1.0);
				coefficients.emplace_back(currentIndex * 2 + 1, keyPoint->index * 2 + 1, -2.0);
				coefficients.emplace_back(currentIndex * 2 + 1, keyPoint->relativeToA->index * 2 + 1, 1.0);
				coefficients.emplace_back(currentIndex * 2 + 1, keyPoint->relativeToB->index * 2 + 1, 1.0);
			}
			break;
		case KeyPointResolution::RelativeToOther:
			if (keyPoint->relativeToA != nullptr)
			{
				coefficients.emplace_back(currentIndex * 2, keyPoint->index * 2, 1.0);
				coefficients.emplace_back(currentIndex * 2, keyPoint->relativeToA->index * 2, -1.0);
				coefficients.emplace_back(currentIndex * 2 + 1, keyPoint->index * 2 + 1, 1.0);
				coefficients.emplace_back(currentIndex * 2 + 1, keyPoint->relativeToA->index * 2 + 1, -1.0);
				rightHandSide[currentIndex * 2] = keyPoint->relativeToPoint.x;
				rightHandSide[currentIndex * 2 + 1] = keyPoint->relativeToPoint.y;
			}
			break;
		default:
			break;
		}

		++currentIndex;
	}

	const Eigen::Index rowCount{ static_cast<Eigen::Index>(inputLines.size() * 2) };
	const Eigen::Index variableCount{ static_cast<Eigen::Index>(keyPoints.size() * 2) };

	matrix = Eigen::SparseMatrix<double>(rowCount, variableCount);

	matrix.setFromTriplets(coefficients.begin(), coefficients.end());
	matrix.makeCompressed();
}

size_t Day7::part1()
{
	KeyPoint* shovelPoint{ keyPoints["SHOVEL"].get() };

	resolveKeyPoint(shovelPoint);

	std::cout << "SHOVEL position: (" << shovelPoint->position.x << "," << shovelPoint->position.y << ")\n";

	return 0;
}

size_t Day7::part2()
{
	Eigen::SparseQR<Eigen::SparseMatrix<double>, Eigen::COLAMDOrdering<int>> solver;
	solver.compute(matrix); 

	if (solver.info() != Eigen::Success)
	{
		std::cerr << "Matrix decomposition failed.\n";
		return 1;
	}

	Eigen::VectorXd solution = solver.solve(rightHandSide); 

	if (solver.info() != Eigen::Success)
	{
		std::cerr << "Cannot solve the system.\n";
		return 2;
	}

	const KeyPoint* xPoint{ keyPoints["X"].get() };
	Vector2D<double> position{};
	
	position.x = solution(xPoint->index * 2);
	position.y = solution(xPoint->index * 2 + 1);

	std::cout << "X position: (" << position.x << "," << position.y << ")\n";

	return 0;
}

Day7::KeyPoint* Day7::getOrEmplaceKeyPoint(std::string const& name)
{
	auto [iter, inserted] { keyPoints.try_emplace(name, std::make_unique<KeyPoint>()) };

	if (inserted)
	{
		iter->second->pointName = name;
		iter->second->index = nextKeyPointIndex++;
	}

	return iter->second.get();
}

void Day7::resolveKeyPoint(KeyPoint* keyPoint)
{
	if (keyPoint->resolution == KeyPointResolution::RelativeToOther && keyPoint->relativeToA != nullptr)
	{
		resolveKeyPoint(keyPoint->relativeToA);
		keyPoint->position = keyPoint->relativeToA->position + keyPoint->relativeToPoint;
		keyPoint->resolution = KeyPointResolution::Resolved;
	}
	else if (keyPoint->resolution == KeyPointResolution::BetweenOther && keyPoint->relativeToA != nullptr && keyPoint->relativeToB != nullptr)
	{
		resolveKeyPoint(keyPoint->relativeToA);
		resolveKeyPoint(keyPoint->relativeToB);
		keyPoint->position = (keyPoint->relativeToA->position + keyPoint->relativeToB->position) / 2;
		keyPoint->resolution = KeyPointResolution::Resolved;
	}
}

#endif // AOC_USE_EIGEN
