#include "common.hpp"

using namespace std;
using namespace engine;

vector<Squad> engine::rankSquads(const vector<Squad> &squads, const string &mode) {
    vector<Squad> ranked = squads;
    if (mode == "name") {
        sort(ranked.begin(), ranked.end(), [](const Squad &left, const Squad &right) {
            return left.id < right.id;
        });
        return ranked;
    }
    sort(ranked.begin(), ranked.end(), [&mode](const Squad &left, const Squad &right) {
        if (mode == "strength") {
            if (left.strength != right.strength) return left.strength > right.strength;
        } else {
            i64 leftScore = left.score();
            i64 rightScore = right.score();
            if (leftScore != rightScore) return leftScore > rightScore;
            if (left.strength != right.strength) return left.strength > right.strength;
        }
        return left.id < right.id;
    });
    return ranked;
}

vector<Squad> engine::query(const vector<Squad> &squads, const SquadFilter &filter,
                            const string &mode, bool hasTop, int top) {
    vector<Squad> selected;
    for (const Squad &squad : squads) {
        if (filter.hasType && squad.unit != filter.type) continue;
        if (filter.hasStance && squad.stance != filter.stance) continue;
        if (filter.hasSector && squad.sector != filter.sector) continue;
        if (filter.hasMin && squad.strength < filter.minStrength) continue;
        if (filter.hasMax && squad.strength > filter.maxStrength) continue;
        selected.push_back(squad);
    }
    vector<Squad> ranked = rankSquads(selected, mode);
    if (hasTop) {
        int keep = min<int>(top, static_cast<int>(ranked.size()));
        ranked.resize(static_cast<size_t>(keep));
    }
    return ranked;
}
