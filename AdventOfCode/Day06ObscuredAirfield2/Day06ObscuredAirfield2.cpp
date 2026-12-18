// Day06ObscuredAirfield2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#if defined(__GNUC__) ||defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wc++98-compat"
#pragma GCC diagnostic ignored "-Wc++98-compat-pedantic"
#endif

#include <chrono>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <memory>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Point {
    long long x = 0;
    long long y = 0;

    Point operator+(const Point& o) const { return { x + o.x, y + o.y }; }
    Point operator-(const Point& o) const { return { x - o.x, y - o.y }; }
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

struct node {
    size_t id;
    std::vector<node*> children;
};

class LightGrid {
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

    // Reconstructs relative integer grid coordinates for all nodes
    std::unordered_map<std::size_t, Point> buildRelativeGrid() const {
        std::vector<node*> corners;
        for (const auto& [id, ptr] : nodes_) {
            if (ptr->children.size() == 2) {
                corners.push_back(ptr.get());
            }
        }
        if (corners.size() != 4) {
            throw std::runtime_error("Expected exactly four corner nodes in the grid.");
        }

        const auto distancesFrom = [](node* start) {
            std::unordered_map<node*, std::size_t> distances;
            std::queue<node*> pending;
            distances.emplace(start, 0);
            pending.push(start);

            while (!pending.empty()) {
                node* current = pending.front();
                pending.pop();
                const std::size_t nextDistance = distances.at(current) + 1;
                for (node* neighbor : current->children) {
                    if (distances.emplace(neighbor, nextDistance).second) {
                        pending.push(neighbor);
                    }
                }
            }
            return distances;
        };

        node* firstCorner = corners.front();
        const auto firstDistances = distancesFrom(firstCorner);
        if (firstDistances.size() != nodes_.size()) {
            throw std::runtime_error("The grid graph is disconnected.");
        }

        node* secondCorner = nullptr;
        std::size_t sideLength = 0;
        for (node* corner : corners) {
            if (corner == firstCorner) continue;
            const std::size_t distance = firstDistances.at(corner);
            if (!secondCorner || distance < sideLength) {
                secondCorner = corner;
                sideLength = distance;
            }
        }

        const auto secondDistances = distancesFrom(secondCorner);
        if (secondDistances.size() != nodes_.size()) {
            throw std::runtime_error("The grid graph is disconnected.");
        }

        const long long sideLengthSigned = static_cast<long long>(sideLength);
        std::unordered_map<std::size_t, Point> result;
        result.reserve(nodes_.size());
        for (const auto& [id, ptr] : nodes_) {
            const long long firstDistance = static_cast<long long>(firstDistances.at(ptr.get()));
            const long long secondDistance = static_cast<long long>(secondDistances.at(ptr.get()));
            const long long twiceX = firstDistance - secondDistance + sideLengthSigned;
            const long long twiceY = firstDistance + secondDistance - sideLengthSigned;
            if (twiceX < 0 || twiceY < 0 || twiceX % 2 != 0 || twiceY % 2 != 0) {
                throw std::runtime_error("The graph does not have a consistent rectangular grid layout.");
            }
            result.emplace(id, Point{ twiceX / 2, twiceY / 2 });
        }
        return result;
    }

    // Transforms a grid point using 3 known anchor IDs and their target coordinates
    Point mapCoordinate(std::size_t target_id,
        const std::array<std::size_t, 3>& anchor_ids,
        const std::array<Point, 3>& target_anchors) const {
        auto grid = buildRelativeGrid();
        const auto getGridPoint = [&grid](std::size_t id) {
            const auto it = grid.find(id);
            if (it == grid.end()) {
                throw std::runtime_error("Node ID " + std::to_string(id) + " is not present in the reconstructed grid.");
            }
            return it->second;
        };

        Point g0 = getGridPoint(anchor_ids[0]);
        Point g1 = getGridPoint(anchor_ids[1]);
        Point g2 = getGridPoint(anchor_ids[2]);
        Point gq = getGridPoint(target_id);

        // Basis vectors in relative grid space
        Point dg1 = g1 - g0;
        Point dg2 = g2 - g0;
        Point dq = gq - g0;

        // Basis vectors in target coordinate space
        Point dt1 = target_anchors[1] - target_anchors[0];
        Point dt2 = target_anchors[2] - target_anchors[0];

        // Solve dq = a * dg1 + b * dg2 using Cramer's rule
        long long det = dg1.x * dg2.y - dg1.y * dg2.x;
        if (det == 0) {
            throw std::runtime_error("Anchor points are collinear; orientation is ambiguous.");
        }

        long long num_a = dq.x * dg2.y - dq.y * dg2.x;
        long long num_b = dg1.x * dq.y - dg1.y * dq.x;

        // Exact integer arithmetic (valid whenever grid transformation is integer-aligned)
        long long out_x = target_anchors[0].x + (num_a * dt1.x + num_b * dt2.x) / det;
        long long out_y = target_anchors[0].y + (num_a * dt1.y + num_b * dt2.y) / det;

        return { out_x, out_y };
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
    LightGrid ids;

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

    if (ids.get(2026)) {
        Point p2026 = ids.mapCoordinate(
            2026,
            { 1, 2, 3 },
            { { { 47, 30 },{ 29, 59 },{ 56, 35 } } }
        );
        std::cout << "Actual light 2026 coordinates: " << p2026.x << "," << p2026.y << "\n";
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

