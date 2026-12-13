// Day04PerilousPier2.cpp : This file contains the 'main' function. Program execution begins and ends there.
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

struct Result {
    size_t length;
    std::string pattern;
};

static bool validCharacters(const std::string& s) {
    const std::string alphabet = "roygbv";

    for (char c : s) {
        if (c != '?' && alphabet.find(c) == std::string::npos) {
            return false;
        }
    }
    return true;
}

static Result findShortestPeriod(const std::string& s) {
    const size_t n = s.size();

    if (n == 0 || !validCharacters(s)) {
        return { 0, "" };
    }

    // Prøv stigende mønsterlængder: den første gyldige er den korteste.
    for (size_t len = 1; len <= n; ++len) {
        std::vector<char> fixed(len, '\0');
        bool matches = true;

        for (size_t i = 0; i < n; ++i) {
            if (s[i] == '?') continue;

            char& slot = fixed[i % len];
            if (slot != '\0' && slot != s[i]) {
                matches = false;
                break;
            }
            slot = s[i];
        }

        if (!matches) continue;

        // Ubestemte positioner kan være et vilkårligt tilladt tegn.
        std::string pattern(len, 'r');
        for (size_t i = 0; i < len; ++i) {
            if (fixed[i] != '\0') {
                pattern[i] = fixed[i];
            }
        }

        // Hvis teksten indeholder et helt konkret vindue, kan det bruges
        // som mønsterets repræsentation (en mulig rotation af mønsteret).
        for (size_t start = 0; start + len <= n; ++start) {
            bool allConcrete = true;
            for (size_t j = 0; j < len; ++j) {
                if (s[start + j] == '?') {
                    allConcrete = false;
                    break;
                }
            }

            if (allConcrete) {
                pattern = s.substr(start, len);
                break;
            }
        }

        return { len, pattern };
    }

    return { 0, "" };
}

int main()
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    auto start = std::chrono::high_resolution_clock::now();

    std::string line;
    std::string barcode;
    long results = 0;
    std::string pattern = "roygbv";

    std::ifstream inputfile("input.txt");

    if (!inputfile.is_open()) { std::cerr << "Cannot open file!\n"; return 0; }


    while (std::getline(inputfile, line)) {

		barcode += line;

    }

    Result result = findShortestPeriod(barcode);

    results += result.length;

    inputfile.close();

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

