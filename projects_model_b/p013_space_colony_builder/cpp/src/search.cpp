#include "common.hpp"
#include <algorithm>
using namespace std;
using namespace engine;

namespace engine {

vector<Colony *> rankColonies(const vector<Colony *> &colonies) {
    vector<Colony *> ranked = colonies;
    sort(ranked.begin(), ranked.end(), [](const Colony *left, const Colony *right) {
        i64 leftScore = colonyScore(*left);
        i64 rightScore = colonyScore(*right);
        if (leftScore != rightScore) {
            return leftScore > rightScore;
        }
        return left->id < right->id;
    });
    return ranked;
}

vector<Colony *> topColonies(const vector<Colony *> &colonies, size_t limit) {
    if (limit == 0) {
        return {};
    }
    vector<Colony *> ranked = rankColonies(colonies);
    vector<Colony *> selected;
    for (Colony *colony : ranked) {
        if (selected.size() >= limit) {
            break;
        }
        selected.push_back(colony);
    }
    return selected;
}

vector<Colony *> findByScore(const vector<Colony *> &colonies, i64 minimum) {
    vector<Colony *> matches;
    for (Colony *colony : colonies) {
        if (colonyScore(*colony) >= minimum) {
            matches.push_back(colony);
        }
    }
    return matches;
}

} // namespace engine
