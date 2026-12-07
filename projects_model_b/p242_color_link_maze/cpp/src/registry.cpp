#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::reset(int w, int h) {
    width = w;
    height = h;
    blocks.clear();
    links.clear();
}

const Block *Registry::find(int id) const {
    for (const Block &block : blocks) {
        if (block.id == id) return &block;
    }
    return nullptr;
}

Block *Registry::find(int id) {
    for (Block &block : blocks) {
        if (block.id == id) return &block;
    }
    return nullptr;
}

bool Registry::occupied(int row, int col) const {
    for (const Block &block : blocks) {
        if (block.row == row && block.col == col) return true;
    }
    return false;
}

bool Registry::hasLink(int a, int b) const {
    for (const Link &link : links) {
        if (link.a == a && link.b == b) return true;
    }
    return false;
}

void Registry::addBlock(const Block &block) { blocks.push_back(block); }
void Registry::addLink(const Link &link) { links.push_back(link); }

map<int, int> Registry::colorCounts() const {
    map<int, int> counts;
    for (const Block &block : blocks) counts[block.color] += 1;
    return counts;
}

vector<vector<int>> Registry::components() const {
    map<int, vector<int>> adjacency;
    for (const Block &block : blocks) adjacency[block.id];
    for (const Link &link : links) {
        adjacency[link.a].push_back(link.b);
        adjacency[link.b].push_back(link.a);
    }
    for (auto &entry : adjacency) sort(entry.second.begin(), entry.second.end());
    set<int> seen;
    vector<vector<int>> groups;
    for (const auto &entry : adjacency) {
        if (seen.count(entry.first)) continue;
        vector<int> stack{entry.first};
        vector<int> members;
        seen.insert(entry.first);
        while (!stack.empty()) {
            int current = stack.back();
            stack.pop_back();
            members.push_back(current);
            for (int next : adjacency[current]) {
                if (!seen.count(next)) {
                    seen.insert(next);
                    stack.push_back(next);
                }
            }
        }
        groups.push_back(members);
    }
    return groups;
}

map<int, int> Registry::degrees() const {
    map<int, int> result;
    for (const Block &block : blocks) result[block.id] = 0;
    for (const Link &link : links) {
        result[link.a] += 1;
        result[link.b] += 1;
    }
    return result;
}
