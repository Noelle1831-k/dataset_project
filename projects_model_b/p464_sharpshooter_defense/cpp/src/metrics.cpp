#include "common.hpp"

using namespace std;
using namespace engine;

static i64 medianValue(const vector<i64>& values) {
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static i64 percentile90(const vector<i64>& values) {
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    size_t rank = static_cast<size_t>((90 * static_cast<i64>(count) + 99) / 100);
    return values[rank - 1];
}

SummaryFields engine::buildSummary(const Registry& registry) {
    vector<i64> scores;
    i64 shots = 0;
    i64 kills = 0;
    for (const auto& entry : registry.snipers) {
        const Sniper& sniper = entry.second;
        scores.push_back(sniper.score);
        shots += sniper.shots;
        kills += sniper.kills;
    }
    sort(scores.begin(), scores.end());
    i64 total = 0;
    for (i64 value : scores) {
        total += value;
    }
    SummaryFields fields;
    fields.baseHp = registry.baseHp;
    fields.ticks = registry.ticks;
    fields.snipers = static_cast<int>(registry.snipers.size());
    fields.enemiesActive = registry.activeEnemyCount();
    fields.eliminated = registry.eliminated;
    fields.breached = registry.breached;
    fields.shots = shots;
    fields.kills = kills;
    fields.meanScore = scores.empty() ? 0 : total / static_cast<i64>(scores.size());
    fields.medianScore = medianValue(scores);
    fields.p90Score = percentile90(scores);
    int outliers = 0;
    for (i64 value : scores) {
        if (value > 2 * fields.meanScore) {
            outliers += 1;
        }
    }
    fields.outliers = outliers;
    return fields;
}

string engine::formatSummary(const SummaryFields& fields) {
    return "REPORT SUMMARY base_hp=" + to_string(fields.baseHp) +
           " ticks=" + to_string(fields.ticks) +
           " snipers=" + to_string(fields.snipers) +
           " enemies_active=" + to_string(fields.enemiesActive) +
           " eliminated=" + to_string(fields.eliminated) +
           " breached=" + to_string(fields.breached) +
           " shots=" + to_string(fields.shots) +
           " kills=" + to_string(fields.kills) +
           " mean_score=" + to_string(fields.meanScore) +
           " median_score=" + to_string(fields.medianScore) +
           " p90_score=" + to_string(fields.p90Score) +
           " outliers=" + to_string(fields.outliers);
}

string engine::formatSniperRows(const vector<const Sniper*>& rows) {
    string body;
    for (size_t index = 0; index < rows.size(); index += 1) {
        if (index > 0) {
            body += ",";
        }
        const Sniper* row = rows[index];
        body += "S:" + row->ident + ":" + to_string(row->lane) + ":" +
                to_string(row->score) + ":" + to_string(row->kills) + ":" +
                to_string(row->ammo);
    }
    return "entries=[" + body + "]";
}

string engine::formatEnemyRows(const vector<const Enemy*>& rows) {
    string body;
    for (size_t index = 0; index < rows.size(); index += 1) {
        if (index > 0) {
            body += ",";
        }
        const Enemy* row = rows[index];
        body += "E:" + row->ident + ":" + to_string(row->lane) + ":" +
                to_string(row->hp) + ":" + to_string(row->progress);
    }
    return "entries=[" + body + "]";
}

string engine::formatRank(const vector<const Sniper*>& rows) {
    string body;
    for (size_t index = 0; index < rows.size(); index += 1) {
        if (index > 0) {
            body += ",";
        }
        const Sniper* row = rows[index];
        body += row->ident + ":" + to_string(row->score) + ":" +
                to_string(row->kills);
    }
    return "entries=[" + body + "]";
}
