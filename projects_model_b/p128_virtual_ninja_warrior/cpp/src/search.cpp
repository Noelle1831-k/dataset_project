#include "common.hpp"

#include <algorithm>

using namespace std;

namespace engine {

vector<string> filter_roster(const Registry& registry, i64 minimum,
                             FilterMode wanted) {
    vector<Ninja> rows = registry.all();
    rows.erase(remove_if(rows.begin(), rows.end(), [minimum, wanted](const Ninja& ninja) {
        if (ninja.score < minimum) {
            return true;
        }
        if (wanted == FilterMode::ANY) {
            return false;
        }
        return ninja.status != (wanted == FilterMode::ACTIVE ? Status::ACTIVE
                                                           : Status::DOWN);
    }), rows.end());
    sort(rows.begin(), rows.end(), [](const Ninja& left, const Ninja& right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.ident < right.ident;
    });

    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(rows.size()));
    for (const Ninja& ninja : rows) {
        lines.push_back("NINJA id=" + ninja.ident + " name=" + ninja.name +
                        " score=" + to_string(ninja.score) + " hp=" +
                        to_string(ninja.hp) + " stamina=" +
                        to_string(ninja.stamina) + " stealth=" +
                        to_string(ninja.stealth) + " missions=" +
                        to_string(ninja.missions) + " status=" +
                        status_text(ninja.status));
    }
    return lines;
}

vector<string> leaderboard(const Registry& registry, i64 limit) {
    vector<Ninja> rows = registry.all();
    sort(rows.begin(), rows.end(), [](const Ninja& left, const Ninja& right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.missions != right.missions) {
            return left.missions > right.missions;
        }
        return left.ident < right.ident;
    });
    if (static_cast<i64>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }

    vector<string> lines;
    lines.push_back("OK RANK count=" + to_string(rows.size()));
    i64 rank = 1;
    for (const Ninja& ninja : rows) {
        lines.push_back("RANK rank=" + to_string(rank) + " id=" + ninja.ident +
                        " score=" + to_string(ninja.score) + " missions=" +
                        to_string(ninja.missions) + " tier=" +
                        tier_for(ninja.score));
        ++rank;
    }
    return lines;
}

}  // namespace engine
