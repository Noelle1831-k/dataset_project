#include "common.hpp"

using namespace std;

namespace engine {

i64 key_value(const Kingdom &kingdom, const string &field) {
    if (field == "score") {
        return kingdom.score();
    }
    if (field == "troops") {
        return kingdom.troops;
    }
    if (field == "gold") {
        return kingdom.gold;
    }
    throw EngineError("RANGE");
}

vector<Kingdom *> scan_range(const vector<Kingdom *> &kingdoms, const string &field,
                             i64 low, i64 high) {
    vector<Kingdom *> hits;
    for (Kingdom *kingdom : kingdoms) {
        i64 value = key_value(*kingdom, field);
        if (value >= low && value <= high) {
            hits.push_back(kingdom);
        }
    }
    return hits;
}

vector<Kingdom *> rank_order(vector<Kingdom *> kingdoms, const string &field) {
    sort(kingdoms.begin(), kingdoms.end(), [&field](const Kingdom *left, const Kingdom *right) {
        i64 left_key = key_value(*left, field);
        i64 right_key = key_value(*right, field);
        if (left_key != right_key) {
            return left_key > right_key;
        }
        return left->kid < right->kid;
    });
    return kingdoms;
}

vector<string> leaderboard(Registry &registry, const string &field, i64 k, i64 low, i64 high) {
    if (registry.size() == 0) {
        throw EngineError("EMPTY");
    }
    vector<Kingdom *> pool = scan_range(registry.all(), field, low, high);
    if (pool.empty()) {
        throw EngineError("EMPTY");
    }
    vector<Kingdom *> ordered = rank_order(pool, field);
    size_t take = static_cast<size_t>(min(k, static_cast<i64>(ordered.size())));
    vector<string> lines;
    for (size_t pos = 0; pos < take; pos += 1) {
        Kingdom *kingdom = ordered[pos];
        lines.push_back("RANK " + to_string(pos + 1) + " " + kingdom->kid + " " +
                        kingdom->house + " " + to_string(key_value(*kingdom, field)));
    }
    lines.push_back("END RANK count=" + to_string(take));
    return lines;
}

}  // namespace engine
