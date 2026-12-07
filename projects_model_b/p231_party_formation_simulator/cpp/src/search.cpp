#include "common.hpp"

using namespace std;
using namespace engine;

Status engine::srch_rank(const PartyMap &parties, const Registry &registry,
                         i64 limit, vector<RankRow> &rows) {
    rows.clear();
    for (const auto &entry : parties) {
        const Party &party = entry.second;
        bool valid = true;
        for (const string &member : party.members) {
            if (!reg_has(registry, member)) {
                valid = false;
                break;
            }
        }
        if (!valid) {
            continue;
        }
        vector<Hero> heroes;
        for (const string &member : party.members) {
            const Hero *hero = reg_find(registry, member);
            if (hero != nullptr) {
                heroes.push_back(*hero);
            }
        }
        ScoreParts parts;
        met_score_components(heroes, parts);
        RankRow row;
        row.party_id = party.id;
        row.score = parts.score;
        row.formed_step = party.formed_step;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.formed_step != right.formed_step) {
            return left.formed_step < right.formed_step;
        }
        return left.party_id < right.party_id;
    });
    if (limit >= 0 && rows.size() > static_cast<size_t>(limit)) {
        rows.resize(static_cast<size_t>(limit));
    }
    for (size_t index = 0; index < rows.size(); ++index) {
        rows[index].rank = static_cast<i64>(index) + 1;
    }
    return Status::Ok;
}
