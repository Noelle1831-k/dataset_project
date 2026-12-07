#include "common.hpp"

using namespace std;

namespace engine {

static bool rankLess(const Roll &left, const Roll &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.sum != right.sum) {
        return left.sum > right.sum;
    }
    return left.id < right.id;
}

vector<Roll> filterBySum(const vector<Roll> &records, i64 low, i64 high) {
    vector<Roll> kept;
    for (size_t i = 0; i < records.size(); ++i) {
        if (records[i].sum >= low && records[i].sum <= high) {
            kept.push_back(records[i]);
        }
    }
    return kept;
}

vector<Roll> sortRolls(const vector<Roll> &records) {
    vector<Roll> sorted = records;
    sort(sorted.begin(), sorted.end(), rankLess);
    return sorted;
}

vector<string> leaderboard(const vector<Roll> &records, i64 k) {
    vector<Roll> ranked = sortRolls(records);
    vector<string> lines;
    const i64 limit = min(k, static_cast<i64>(ranked.size()));
    for (i64 i = 0; i < limit; ++i) {
        const Roll &record = ranked[static_cast<size_t>(i)];
        lines.push_back("RANK " + to_string(i + 1) + " ID=" + to_string(record.id) +
                        " SCORE=" + to_string(record.score) + " SUM=" + to_string(record.sum));
    }
    return lines;
}

pair<i64, i64> scanExtremes(const vector<Roll> &records) {
    i64 best = records[0].sum;
    i64 worst = records[0].sum;
    for (size_t i = 0; i < records.size(); ++i) {
        if (records[i].sum > best) {
            best = records[i].sum;
        }
        if (records[i].sum < worst) {
            worst = records[i].sum;
        }
    }
    return make_pair(best, worst);
}

}
