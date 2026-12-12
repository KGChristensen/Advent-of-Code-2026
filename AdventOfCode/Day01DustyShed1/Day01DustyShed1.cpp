// Day01DustyShed1.cpp : This file contains the 'main' function. Program execution begins and ends there.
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
#include <unordered_map>
#include <set>
#include <vector>
#include <numeric>
#include <functional>
#include <algorithm>
#include <iterator>
#include <ranges>

int main()
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    auto start = std::chrono::high_resolution_clock::now();

    std::string line;
    std::unordered_map<long, std::size_t> ids;
    long results = 1;

    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) { std::cerr << "Cannot open file!\n"; return 0; }

    while (std::getline(inputfile, line)) {
        ids[std::stol(line)]++;
    }

    inputfile.close();

    std::vector<std::pair<long, std::size_t>> sortedIds(ids.begin(), ids.end());

    const std::size_t topCount = std::min(sortedIds.size(), std::size_t{ 3 });

    std::partial_sort(sortedIds.begin(), sortedIds.begin() + static_cast<long long>(topCount), sortedIds.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first > b.first;
    });

    for (std::size_t i = 0; i < topCount; ++i) {
        results *= sortedIds[i].first;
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
