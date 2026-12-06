#include "app.hpp"

#include <algorithm>

int compare(const Game& left, const Game& right) {
    long long lp = left.points();
    long long rp = right.points();
    if (lp != rp) {
        return lp > rp ? -1 : 1;
    }
    if (left.goals != right.goals) {
        return left.goals > right.goals ? -1 : 1;
    }
    if (left.team != right.team) {
        return left.team < right.team ? -1 : 1;
    }
    if (left.gid != right.gid) {
        return left.gid < right.gid ? -1 : 1;
    }
    return 0;
}

namespace {

bool rowBefore(const Game& left, const Game& right) {
    return compare(left, right) < 0;
}

}

std::vector<Game> sortRows(std::vector<Game> rows) {
    std::sort(rows.begin(), rows.end(), rowBefore);
    return rows;
}

std::vector<Game> topK(const std::vector<Game>& rows, std::size_t k) {
    std::vector<Game> picked;
    if (k == 0) {
        return picked;
    }
    std::vector<Game> source = sortRows(rows);
    std::size_t index = 0;
    while (index < source.size()) {
        if (picked.size() >= k) {
            break;
        }
        picked.push_back(source[index]);
        index += 1;
    }
    return picked;
}

std::vector<Game> mergeSorted(const std::vector<Game>& left,
                              const std::vector<Game>& right) {
    std::vector<Game> merged;
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < left.size() && j < right.size()) {
        if (compare(left[i], right[j]) <= 0) {
            merged.push_back(left[i]);
            i += 1;
        } else {
            merged.push_back(right[j]);
            j += 1;
        }
    }
    while (i < left.size()) {
        merged.push_back(left[i]);
        i += 1;
    }
    while (j < right.size()) {
        merged.push_back(right[j]);
        j += 1;
    }
    return merged;
}

std::string leader(App& app) {
    std::map<std::string, long long> totals;
    std::vector<Game> rows = app.store.all();
    for (std::size_t i = 0; i < rows.size(); ++i) {
        totals[rows[i].team] += rows[i].points();
    }
    std::string bestName;
    long long bestValue = -1;
    for (std::map<std::string, long long>::iterator it = totals.begin();
         it != totals.end(); ++it) {
        if (it->second > bestValue) {
            bestValue = it->second;
            bestName = it->first;
        }
    }
    return bestName;
}

std::vector<std::pair<int, Game> > rankPositions(const std::vector<Game>& rows,
                                                 std::size_t limit) {
    std::vector<Game> ranked = topK(rows, limit);
    std::vector<std::pair<int, Game> > out;
    for (std::size_t i = 0; i < ranked.size(); ++i) {
        out.push_back(std::make_pair(static_cast<int>(i + 1), ranked[i]));
    }
    return out;
}
