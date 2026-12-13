// Day05RhythmicFactory2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#if defined(__GNUC__) ||defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wc++98-compat"
#pragma GCC diagnostic ignored "-Wc++98-compat-pedantic"
#endif

#include <chrono>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <queue>
#include <set>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <numeric>

static long decimaltoOctal(long deciNum)
{

	// initializations
	long octalNum = 0, countval = 1;
	//long dNo = deciNum;

	while (deciNum != 0) {

		// decimals remainder is calculated
		long remainder = deciNum % 8;

		// storing the octalvalue
		octalNum += remainder * countval;

		// storing exponential value
		countval = countval * 10;
		deciNum /= 8;
	}
	//cout << octalNum << endl;
	return octalNum;
}

static long calc(const long v, std::string instruction) {

	long result = 0;

	switch (instruction[1]) {
	case 'o':
		result = decimaltoOctal(v);
		break;
	case 'b':
		result = (v <= 9 ? 0 : static_cast<long>(std::floor(v / 10)));
		break;
	case '*': {
		const long multiplier = std::stol(instruction.substr(2, instruction.length() - 1));
		result = v * multiplier;
		break;
	}
	case '/': {
		const long divisor = std::stol(instruction.substr(2, instruction.length() - 1));
		result = static_cast<long>(std::floor(v / divisor));
		break;
	}
	case '0':
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9':
		if (instruction.find_first_of(">") != std::string::npos) {
			const char from = instruction[1];
			const char to = instruction[4];

			std::string vStr = std::to_string(v);

			std::string tmpResult;

			for (char ch : vStr) {
				if (ch == from)
					tmpResult += to;
				else
					tmpResult += ch;
			}

			result = std::stol(tmpResult);

		}
		else {
			const long digit = std::stol(instruction.substr(1, instruction.length() - 1));
			result = (v == 0) ? digit : (v * 10 + digit);
		}
		break;
	default:

		break;

	}


	return result;
}

static void explore(const std::vector<std::string>& instructions, std::unordered_set<long>& numbers) {
	std::queue<long> pending;
	pending.push(0);

	while (!pending.empty()) {
		const long v = pending.front();
		pending.pop();

		if (std::to_string(v).length() > 4 || !numbers.insert(v).second) {
			continue;
		}

		for (const auto& instruction : instructions) {
			pending.push(calc(v, instruction));
		}
	}
}

int main()
{
	auto start = std::chrono::high_resolution_clock::now();

	std::string line;
	std::unordered_set<long> numbers;
	std::vector<std::string> instructions;
	//long results = 0;

	std::ifstream inputfile("input.txt");

	if (!inputfile.is_open()) { std::cerr << "Cannot open file!\n"; return 0; }


	while (std::getline(inputfile, line)) {

		std::stringstream buttons(line);

		std::string button;

		while (std::getline(buttons, button, ' ')) {
			//std::cout << button << "\n";
			instructions.push_back(button);
		}

	}

	/*for (auto comb1 : instructions) {
		for (auto comb2 : instructions) {
			for (auto comb3 : instructions) {
				numbers.insert(calc(calc(calc(0, comb1), comb2), comb3));
			}
		}
	}*/

	explore(instructions, numbers);

	inputfile.close();

	std::cout << "Results: " << std::accumulate(numbers.begin(), numbers.end(), 0) << "\n";

	auto stop = std::chrono::high_resolution_clock::now();

	auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);

	std::cout << "Time taken by function: "
		<< duration.count() << " microseconds\n";
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file

