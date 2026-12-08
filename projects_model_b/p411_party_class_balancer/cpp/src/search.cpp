#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine::search {

vector<CharacterClass> filter_entries(const Registry &registry, const string &role,
                                      i64 min_power, i64 max_cost) {
    vector<CharacterClass> matches;
    for (const auto &entry : registry.all_items()) {
        if (role != "ALL" && entry.role != role) {
            continue;
        }
        if (entry.power < min_power || entry.cost > max_cost) {
            continue;
        }
        matches.push_back(entry);
    }
    return matches;
}

vector<CharacterClass> leaderboard_entries(const Registry &registry, i64 limit) {
    auto ranked = registry.all_items();
    sort(ranked.begin(), ranked.end(), [](const CharacterClass &left, const CharacterClass &right) {
        i64 left_score = dom::score_of(left);
        i64 right_score = dom::score_of(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.id < right.id;
    });
    if (static_cast<i64>(ranked.size()) > limit) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}

vector<CharacterClass> candidate_pool(const Registry &registry, const string &role) {
    vector<CharacterClass> pool;
    for (const auto &entry : registry.all_items()) {
        if (entry.role == role) {
            pool.push_back(entry);
        }
    }
    sort(pool.begin(), pool.end(), [](const CharacterClass &left, const CharacterClass &right) {
        i64 left_score = dom::score_of(left);
        i64 right_score = dom::score_of(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        if (left.cost != right.cost) {
            return left.cost < right.cost;
        }
        return left.id < right.id;
    });
    if (pool.size() > 4) {
        pool.resize(4);
    }
    return pool;
}

static bool ids_before(const vector<CharacterClass> &left,
                       const vector<CharacterClass> &right) {
    size_t common = min(left.size(), right.size());
    for (size_t i = 0; i < common; ++i) {
        if (left[i].id != right[i].id) {
            return left[i].id < right[i].id;
        }
    }
    return left.size() < right.size();
}

static bool is_better(const Recommendation &candidate, const Recommendation &incumbent) {
    if (candidate.value != incumbent.value) {
        return candidate.value > incumbent.value;
    }
    if (candidate.cost != incumbent.cost) {
        return candidate.cost < incumbent.cost;
    }
    return ids_before(candidate.members, incumbent.members);
}

Recommendation recommend_party(const Registry &registry, i64 budget) {
    vector<vector<CharacterClass>> pools(4);
    vector<const CharacterClass *> options[4];
    for (int i = 0; i < 4; ++i) {
        pools[static_cast<size_t>(i)] =
            candidate_pool(registry, dom::role_order()[static_cast<size_t>(i)]);
        if (pools[static_cast<size_t>(i)].empty()) {
            options[i].push_back(nullptr);
        } else {
            for (const auto &entry : pools[static_cast<size_t>(i)]) {
                options[i].push_back(&entry);
            }
        }
    }
    Recommendation best;
    for (const CharacterClass *tank : options[0]) {
        for (const CharacterClass *heal : options[1]) {
            for (const CharacterClass *dps : options[2]) {
                for (const CharacterClass *support : options[3]) {
                    vector<CharacterClass> members;
                    for (const CharacterClass *entry : {tank, heal, dps, support}) {
                        if (entry != nullptr) {
                            members.push_back(*entry);
                        }
                    }
                    if (members.empty()) {
                        continue;
                    }
                    i64 cost = 0;
                    i64 value = 0;
                    for (const auto &entry : members) {
                        cost += entry.cost;
                        value += dom::score_of(entry);
                    }
                    value += 50 * static_cast<i64>(members.size());
                    if (members.size() == 4) {
                        value += 300;
                    }
                    if (cost > budget) {
                        continue;
                    }
                    Recommendation candidate;
                    candidate.found = true;
                    candidate.value = value;
                    candidate.cost = cost;
                    candidate.members = members;
                    if (!best.found || is_better(candidate, best)) {
                        best = candidate;
                    }
                }
            }
        }
    }
    return best;
}

} // namespace engine::search
