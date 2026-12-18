// Day06ObscuredAirfield1.cpp : This file contains the 'main' function. Program execution begins and ends there.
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
#include <unordered_map>

struct node {
	size_t id;
	std::vector<node*> children;
};

class Graph {
public:
    node* getOrCreate(std::size_t id) {
        auto [it, inserted] = nodes_.try_emplace(id, nullptr);
        if (inserted) {
            it->second = std::make_unique<node>(node{ id,{} });
        }
        return it->second.get();
    }

    node* get(std::size_t id) const {
        auto it = nodes_.find(id);
        return (it != nodes_.end()) ? it->second.get() : nullptr;
    }

    // Adds an undirected edge so traversal works in both directions
    void addUndirectedEdge(std::size_t a_id, std::size_t b_id) {
        node* a = getOrCreate(a_id);
        node* b = getOrCreate(b_id);
        if (std::find(a->children.begin(), a->children.end(), b) == a->children.end()) {
            a->children.push_back(b);
        }
        if (std::find(b->children.begin(), b->children.end(), a) == b->children.end()) {
            b->children.push_back(a);
        }
    }

    // Parses lines formatted like "5-7,6,2"
    void parseLine(const std::string& line) {
        auto dash = line.find('-');
        if (dash == std::string::npos) return;

        std::size_t src = std::stoull(line.substr(0, dash));
        std::stringstream ss(line.substr(dash + 1));
        std::string token;

        while (std::getline(ss, token, ',')) {
            if (!token.empty()) {
                addUndirectedEdge(src, std::stoull(token));
            }
        }
    }

    // Finds the graph center (node with minimum eccentricity)
    node* findGraphCenter() const {
        node* center = nullptr;
        std::size_t min_eccentricity = std::numeric_limits<std::size_t>::max();

        for (const auto& [id, start_ptr] : nodes_) {
            std::unordered_map<node*, std::size_t> dist;
            std::queue<node*> q;

            dist[start_ptr.get()] = 0;
            q.push(start_ptr.get());
            std::size_t max_dist = 0;

            while (!q.empty()) {
                node* curr = q.front();
                q.pop();

                for (node* next : curr->children) {
                    if (dist.find(next) == dist.end()) {
                        dist[next] = dist[curr] + 1;
                        max_dist = std::max(max_dist, dist[next]);
                        q.push(next);
                    }
                }
            }

            // Ensure the graph is connected from this node
            if (dist.size() == nodes_.size() && max_dist < min_eccentricity) {
                min_eccentricity = max_dist;
                center = start_ptr.get();
            }
        }

        return center;
    }

private:
    std::unordered_map<std::size_t, std::unique_ptr<node>> nodes_;
};

int main()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	auto start = std::chrono::high_resolution_clock::now();

	std::string line;
	long results = 0;
	Graph ids;
	
	std::ifstream inputfile("input.txt");

	if (!inputfile.is_open()) { std::cerr << "Cannot open file!\n"; return 0; }

	while (std::getline(inputfile, line)) {

		size_t pos = line.find_first_of("-");

		size_t id = std::stoul(line.substr(0, pos));
		//std::cout << id << " = ";

		std::stringstream subIds(line.substr(pos + 1));
		std::string subId;
		while (std::getline(subIds, subId, ',')) {
			//std::cout << subId << " ";
			size_t subIdNum = std::stoul(subId);
			ids.addUndirectedEdge(id, subIdNum);
		}

		
		//std::cout << "\n";
		//results++;
	}

    if (node* mid = ids.findGraphCenter()) {
        std::cout << "Middle node ID: " << mid->id << '\n'; // Prints 6
    }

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

