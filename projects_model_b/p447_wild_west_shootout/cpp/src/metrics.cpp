#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::met_mean(const vector<i64>& values) {
    i64 total = 0;
    for (i64 value : values) total += value;
    return values.empty() ? 0 : total / static_cast<i64>(values.size());
}

i64 engine::met_median(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

i64 engine::met_percentile(vector<i64> values, i64 percent) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    i64 count = static_cast<i64>(values.size());
    i64 rank = (percent * count + 99) / 100;
    i64 index = max<i64>(0, min<i64>(count - 1, rank - 1));
    return values[static_cast<size_t>(index)];
}

Summary engine::met_summarize(const vector<Combatant>& entities) {
    vector<i64> scores;
    vector<i64> hitPoints;
    Summary summary;
    summary.count = static_cast<i64>(entities.size());
    for (const Combatant& entity : entities) {
        scores.push_back(entity.score());
        hitPoints.push_back(entity.hp);
        if (entity.status == "up") ++summary.up;
    }
    summary.meanHp = met_mean(hitPoints);
    summary.medianScore = met_median(scores);
    summary.p90Score = met_percentile(scores, 90);
    return summary;
}

string engine::met_combatant(const Combatant& entity) {
    ostringstream out;
    out << "C " << entity.ident << " name=" << entity.name
        << " role=" << entity.role << " hp=" << entity.hp
        << " ammo=" << entity.ammo << " acc=" << entity.acc
        << " bounty=" << entity.bounty << " kills=" << entity.kills
        << " status=" << entity.status << " score=" << entity.score();
    return out.str();
}

vector<string> engine::met_filter(const vector<Combatant>& entities) {
    Summary summary = met_summarize(entities);
    vector<string> lines;
    ostringstream head;
    head << "FILTER count=" << summary.count << " up=" << summary.up
         << " mean_hp=" << summary.meanHp
         << " median_score=" << summary.medianScore;
    lines.push_back(head.str());
    for (const Combatant& entity : entities) {
        lines.push_back(met_combatant(entity));
    }
    return lines;
}

vector<string> engine::met_leaderboard(const string& metric,
                                       const vector<Combatant>& entities) {
    vector<string> lines;
    ostringstream head;
    head << "LEADERBOARD metric=" << metric
         << " count=" << entities.size();
    lines.push_back(head.str());
    for (size_t index = 0; index < entities.size(); ++index) {
        const Combatant& entity = entities[index];
        ostringstream row;
        row << "RANK " << index + 1 << " id=" << entity.ident
            << " value=" << srch_metric(entity, metric)
            << " score=" << entity.score();
        lines.push_back(row.str());
    }
    return lines;
}
