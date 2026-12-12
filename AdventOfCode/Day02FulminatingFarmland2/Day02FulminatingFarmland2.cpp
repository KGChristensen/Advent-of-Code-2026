// Day02FulminatingFarmland2.cpp : This file contains the 'main' function. Program execution begins and ends there.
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

int main()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	auto start = std::chrono::high_resolution_clock::now();

	char ch, ch2;
	long results = 0;

	const std::string pattern = "roygbv";

	std::ifstream inputfile("input.txt");

	if (!inputfile.is_open()) { std::cerr << "Cannot open file!\n"; return 0; }

	size_t prev = 0;
	size_t count = 0;
	size_t idx = 0;

	std::string program = "";

	while (inputfile.get(ch2))
	{
		program += ch2;
	}

	std::sort(program.begin(), program.end(), [&pattern] (const char a, const char b) -> bool { 
		return (pattern.find_first_of(a) +(a=='r'?6:0)) > (pattern.find_first_of(b) + (b == 'r' ? 6 : 0));
	});

	std::cout << "Sorted program: " << program << "\n";

	inputfile.close();

	if (program[0] == 'r') results = 6;
	std::stringstream inputfileSorted(program);

	inputfileSorted.get(ch);
	while (true) {

		char pch = pattern[idx];

		if (pch == ch) {
			results += count - prev;
			inputfileSorted.get(ch);
			prev = count;
		}

		idx++;
		if (idx >= pattern.length()) {
			idx = 0;
		}
		count++;
		if (!inputfileSorted) {
			break;
		}
	}

	std::cout << "Results: " << results << "\n";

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

