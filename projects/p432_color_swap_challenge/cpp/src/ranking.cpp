#include "app.hpp"

#include <algorithm>

namespace {
bool candidateLess(const Candidate &a, const Candidate &b) {
    if (a.matches != b.matches) {
        return a.matches > b.matches;
    }
    if (a.r1 != b.r1) {
        return a.r1 < b.r1;
    }
    if (a.c1 != b.c1) {
        return a.c1 < b.c1;
    }
    if (a.r2 != b.r2) {
        return a.r2 < b.r2;
    }
    return a.c2 < b.c2;
}
}

Candidate bestSwap(const std::vector<Candidate> &candidates) {
    Candidate empty;
    empty.r1 = -1;
    empty.c1 = -1;
    empty.r2 = -1;
    empty.c2 = -1;
    empty.matches = 0;
    if (candidates.empty()) {
        return empty;
    }
    std::vector<Candidate> ordered = candidates;
    std::sort(ordered.begin(), ordered.end(), candidateLess);
    return ordered.front();
}

std::vector<int> rankColors(const std::vector<int> &counts) {
    std::vector<int> order;
    for (std::size_t i = 0; i < counts.size(); i += 1) {
        order.push_back(static_cast<int>(i));
    }
    std::sort(order.begin(), order.end(), [&counts](int a, int b) {
        if (counts[static_cast<std::size_t>(a)] != counts[static_cast<std::size_t>(b)]) {
            return counts[static_cast<std::size_t>(a)] > counts[static_cast<std::size_t>(b)];
        }
        return a < b;
    });
    return order;
}

int topColor(const std::vector<int> &counts) {
    std::vector<int> order = rankColors(counts);
    if (order.empty()) {
        return -1;
    }
    return order.front();
}
