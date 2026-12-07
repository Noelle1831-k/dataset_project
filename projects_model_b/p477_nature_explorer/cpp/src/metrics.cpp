#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

i64 medianConf(const vector<i64> &values) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t size = ordered.size();
    if (size == 0) {
        return 0;
    }
    if (size % 2 == 1) {
        return ordered[size / 2];
    }
    return (ordered[size / 2 - 1] + ordered[size / 2]) / 2;
}

i64 percentile90Conf(const vector<i64> &values) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t size = ordered.size();
    if (size == 0) {
        return 0;
    }
    size_t index = static_cast<size_t>((9 * static_cast<i64>(size) + 9) / 10 - 1);
    if (index > size - 1) {
        index = size - 1;
    }
    return ordered[index];
}

Summary summarize(const Registry &registry,
                  const vector<Observation> &observations) {
    Summary summary;
    summary.observations = static_cast<i64>(observations.size());
    i64 confSum = 0;
    vector<i64> confs;
    map<string, bool> seenSpecies;
    map<string, i64> habitats;
    for (const Observation &observation : observations) {
        summary.units += observation.count;
        summary.points += observation.points;
        confSum += observation.conf;
        confs.push_back(observation.conf);
        const Species *species = registry.getSpecies(observation.sid);
        if (species == nullptr) {
            continue;
        }
        seenSpecies[species->sid] = true;
        if (species->rarity >= RARE_RARITY) {
            ++summary.rareObs;
        }
        habitats[species->habitat] += 1;
    }
    summary.species = static_cast<i64>(seenSpecies.size());
    if (summary.observations > 0) {
        summary.meanConfBp = (confSum * 100) / summary.observations;
    }
    summary.medianConf = medianConf(confs);
    summary.p90Conf = percentile90Conf(confs);
    i64 best = 0;
    for (const auto &pair : habitats) {
        if (pair.second > best) {
            best = pair.second;
            summary.topHabitat = pair.first;
        }
    }
    return summary;
}

string renderReport(const Summary &summary) {
    return "OK REPORT species=" + to_string(summary.species) +
        " observations=" + to_string(summary.observations) +
        " units=" + to_string(summary.units) +
        " points=" + to_string(summary.points) +
        " mean_conf_bp=" + to_string(summary.meanConfBp) +
        " median_conf=" + to_string(summary.medianConf) +
        " p90_conf=" + to_string(summary.p90Conf) +
        " rare_obs=" + to_string(summary.rareObs) +
        " top_habitat=" + summary.topHabitat;
}

vector<string> renderLeaderboard(const vector<RankRow> &rows) {
    vector<string> lines;
    lines.push_back("OK LEADERBOARD count=" + to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); ++index) {
        const RankRow &row = rows[index];
        lines.push_back("RANK pos=" + to_string(index + 1) +
            " sid=" + row.sid +
            " name=" + row.name +
            " points=" + to_string(row.points) +
            " observations=" + to_string(row.observations));
    }
    return lines;
}

}  // namespace engine
