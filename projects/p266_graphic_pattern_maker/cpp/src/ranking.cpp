#include "app.hpp"

#include <algorithm>

void histogram(const Canvas &canvas, std::map<int, int> &counts) {
    for (size_t i = 0; i < canvas.cells.size(); i += 1) {
        int value = canvas.cells[i];
        if (value == 0) {
            continue;
        }
        std::map<int, int>::iterator it = counts.find(value);
        if (it == counts.end()) {
            counts[value] = 1;
        } else {
            it->second += 1;
        }
    }
}

std::vector<std::pair<int, int>> rankColors(const std::map<int, int> &counts) {
    std::vector<std::pair<int, int>> entries;
    for (std::map<int, int>::const_iterator it = counts.begin(); it != counts.end(); ++it) {
        entries.push_back(std::make_pair(it->first, it->second));
    }
    std::sort(entries.begin(), entries.end(),
              [](const std::pair<int, int> &left, const std::pair<int, int> &right) {
                  if (left.second != right.second) {
                      return left.second > right.second;
                  }
                  return left.first < right.first;
              });
    return entries;
}

std::vector<std::pair<int, int>> topColors(const std::map<int, int> &counts, int limit) {
    std::vector<std::pair<int, int>> ranked = rankColors(counts);
    if (limit <= 0) {
        return std::vector<std::pair<int, int>>();
    }
    if (limit > static_cast<int>(ranked.size())) {
        return ranked;
    }
    return std::vector<std::pair<int, int>>(ranked.begin(), ranked.begin() + limit);
}

std::string rankLine(const std::map<int, int> &counts) {
    std::vector<std::pair<int, int>> chosen = topColors(counts, 3);
    if (chosen.empty()) {
        return "RANK none";
    }
    std::string line = "RANK ";
    for (size_t i = 0; i < chosen.size(); i += 1) {
        if (i > 0) {
            line += " ";
        }
        line += std::to_string(chosen[i].first) + ":" + std::to_string(chosen[i].second);
    }
    return line;
}
