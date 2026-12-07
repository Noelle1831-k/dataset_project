#include "../src/common.hpp"
using namespace std;
namespace engine {

string renderUnit(const Unit& unit) {
    return "UNIT id=" + unit.ident + " role=" + unit.role + " status=" + unit.status
        + " hp=" + to_string(unit.hp) + " fuel=" + to_string(unit.fuel)
        + " ammo=" + to_string(unit.ammo) + " score=" + to_string(unit.score)
        + " sorties=" + to_string(unit.sorties);
}

vector<string> filterLines(const vector<const Unit *>& units, const Filter& filter) {
    vector<const Unit *> rows;
    for (const Unit *unit : units) {
        if (filter.role.has_value() && unit->role != filter.role.value()) continue;
        if (filter.status.has_value() && unit->status != filter.status.value()) continue;
        if (filter.min_score.has_value() && unit->score < filter.min_score.value()) continue;
        rows.push_back(unit);
    }
    sort(rows.begin(), rows.end(), [](const Unit *left, const Unit *right) {
        return left->ident < right->ident;
    });
    vector<string> lines{"RESULT count=" + to_string(rows.size())};
    for (const Unit *unit : rows) lines.push_back(renderUnit(*unit));
    return lines;
}

vector<string> leaderboardLines(const vector<const Unit *>& units, i64 limit) {
    vector<const Unit *> ranked = units;
    sort(ranked.begin(), ranked.end(), [](const Unit *left, const Unit *right) {
        if (left->score != right->score) return left->score > right->score;
        return left->ident < right->ident;
    });
    if (static_cast<i64>(ranked.size()) > limit) ranked.resize(static_cast<size_t>(limit));
    vector<string> lines{"LEADERBOARD count=" + to_string(ranked.size())};
    i64 rank = 1;
    for (const Unit *unit : ranked) {
        lines.push_back("RANK rank=" + to_string(rank) + " id=" + unit->ident
            + " score=" + to_string(unit->score));
        rank += 1;
    }
    return lines;
}
}
