#include "../src/app.hpp"

namespace app {

static bool pairLess(const std::pair<std::string, Tile> &left, const std::pair<std::string, Tile> &right) {
    return left.first < right.first;
}

std::vector<std::pair<std::string, Tile>> filterTiles(State &state, int kind) {
    ensureReady(state);
    std::vector<std::pair<std::string, Tile>> result;
    for (std::map<std::string, Tile>::iterator it = state.tiles.begin(); it != state.tiles.end(); ++it) {
        if (kind == 0 || it->second.kind == kind) {
            result.push_back(std::make_pair(it->first, it->second));
        }
    }
    std::sort(result.begin(), result.end(), pairLess);
    return result;
}

std::pair<int, int> componentStats(State &state) {
    ensureReady(state);
    std::vector<std::string> identifiers;
    std::map<std::string, std::vector<std::string>> adjacency;
    for (std::map<std::string, Tile>::iterator it = state.tiles.begin(); it != state.tiles.end(); ++it) {
        identifiers.push_back(it->first);
        adjacency[it->first] = std::vector<std::string>();
    }
    if (identifiers.empty()) {
        return std::make_pair(0, 0);
    }
    for (std::size_t i = 0; i < state.edges.size(); i += 1) {
        adjacency[state.edges[i].first].push_back(state.edges[i].second);
        adjacency[state.edges[i].second].push_back(state.edges[i].first);
    }
    std::vector<std::string> seen;
    int components = 0;
    int largest = 0;
    for (std::size_t i = 0; i < identifiers.size(); i += 1) {
        std::string start = identifiers[i];
        bool visited = false;
        for (std::size_t s = 0; s < seen.size(); s += 1) {
            if (seen[s] == start) {
                visited = true;
                break;
            }
        }
        if (visited) {
            continue;
        }
        components += 1;
        int size = 0;
        std::vector<std::string> stack;
        stack.push_back(start);
        seen.push_back(start);
        while (!stack.empty()) {
            std::string current = stack.back();
            stack.pop_back();
            size += 1;
            std::vector<std::string> &neighbours = adjacency[current];
            for (std::size_t n = 0; n < neighbours.size(); n += 1) {
                std::string next = neighbours[n];
                bool known = false;
                for (std::size_t s = 0; s < seen.size(); s += 1) {
                    if (seen[s] == next) {
                        known = true;
                        break;
                    }
                }
                if (!known) {
                    seen.push_back(next);
                    stack.push_back(next);
                }
            }
        }
        if (size > largest) {
            largest = size;
        }
    }
    return std::make_pair(components, largest);
}

}
