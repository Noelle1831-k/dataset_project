#include "app.hpp"

#include <algorithm>

static bool rankLess(const Fighter &left, const Fighter &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.fid < right.fid;
}

static std::vector<Fighter> rankOrder(const World &world) {
    std::vector<Fighter> rows = world.fighters;
    std::sort(rows.begin(), rows.end(), rankLess);
    return rows;
}

std::string rankRun(World &world, long long limit) {
    std::vector<Fighter> rows = rankOrder(world);
    std::vector<std::string> picked;
    std::size_t index = 0;
    while (index < rows.size() && static_cast<long long>(index) < limit) {
        picked.push_back(rows[index].fid + ":" + std::to_string(rows[index].score));
        index += 1;
    }
    if (picked.empty()) {
        return "OK RANK 0";
    }
    std::string result = "OK RANK " + std::to_string(picked.size());
    for (std::size_t step = 0; step < picked.size(); step += 1) {
        result += " " + picked[step];
    }
    return result;
}

long long bestScore(const World &world) {
    long long best = 0;
    for (std::size_t index = 0; index < world.fighters.size(); index += 1) {
        if (world.fighters[index].score > best) {
            best = world.fighters[index].score;
        }
    }
    return best;
}
