#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 median_of(vector<i64> values) {
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

}  // namespace

Status engine::met_score_components(const vector<Hero> &heroes,
                                    ScoreParts &parts) {
    if (heroes.empty()) {
        return Status::BadArg;
    }
    i64 power_total = 0;
    i64 synergy_total = 0;
    set<string> roles;
    vector<i64> power_values;
    for (const Hero &hero : heroes) {
        power_total += hero.power;
        synergy_total += hero.synergy;
        power_values.push_back(hero.power);
        roles.insert(hero.role);
    }
    const i64 count = static_cast<i64>(heroes.size());
    const i64 avg_power = power_total / count;
    const i64 avg_synergy = synergy_total / count;
    const i64 coverage = static_cast<i64>(roles.size());
    const i64 raw = avg_power * 6 / 10 + avg_synergy * 2 / 10 +
                    coverage * 300 + count * 100;
    parts.score = dom_clamp_score(raw);
    parts.avg_power = avg_power;
    parts.avg_synergy = avg_synergy;
    parts.coverage = coverage;
    parts.median = median_of(power_values);
    return Status::Ok;
}

string engine::met_format_eval(const string &party_id, size_t size,
                               const ScoreParts &parts) {
    return "EVAL party=" + party_id + " score=" + to_string(parts.score) +
           " size=" + to_string(size) + " roles=" + to_string(parts.coverage) +
           " power=" + to_string(parts.avg_power) +
           " synergy=" + to_string(parts.avg_synergy) +
           " median=" + to_string(parts.median);
}

vector<string> engine::met_render_rank(const vector<RankRow> &rows) {
    vector<string> lines;
    for (const RankRow &row : rows) {
        lines.push_back("RANK rank=" + to_string(row.rank) + " party=" +
                        row.party_id + " score=" + to_string(row.score));
    }
    lines.push_back("RANK END count=" + to_string(rows.size()));
    return lines;
}
