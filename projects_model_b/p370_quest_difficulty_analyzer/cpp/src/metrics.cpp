#include "common.hpp"

namespace engine {
using namespace std;

static i64 meanOf(const vector<Quest> &quests) {
    if (quests.empty()) return 0;
    i64 total = 0;
    for (const Quest &quest : quests) total += quest.score();
    return total / static_cast<i64>(quests.size());
}

static vector<i64> sortedScores(const vector<Quest> &quests) {
    vector<i64> values;
    for (const Quest &quest : quests) values.push_back(quest.score());
    sort(values.begin(), values.end());
    return values;
}

static i64 medianOf(const vector<Quest> &quests) {
    if (quests.empty()) return 0;
    vector<i64> values = sortedScores(quests);
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

static i64 percentileOf(const vector<Quest> &quests, i64 pct) {
    if (quests.empty()) return 0;
    vector<i64> values = sortedScores(quests);
    i64 raw = (static_cast<i64>(values.size()) * pct + 99) / 100 - 1;
    i64 index = max<i64>(0, min<i64>(raw, static_cast<i64>(values.size()) - 1));
    return values[static_cast<size_t>(index)];
}

Summary metSummary(const vector<Quest> &quests) {
    Summary summary;
    summary.count = static_cast<i64>(quests.size());
    summary.mean = meanOf(quests);
    summary.median = medianOf(quests);
    summary.p90 = percentileOf(quests, 90);
    return summary;
}

vector<string> metRenderQuests(const vector<Quest> &quests, const string &label) {
    vector<string> lines{label + " count=" + to_string(quests.size())};
    for (const Quest &quest : quests) lines.push_back(quest.line());
    return lines;
}

vector<string> metRenderLeaderboard(const vector<Quest> &rows) {
    Summary summary = metSummary(rows);
    if (summary.count == 0) return {"ERR EMPTY"};
    vector<string> lines{"LEADERBOARD count=" + to_string(summary.count) +
                         " mean=" + to_string(summary.mean) +
                         " median=" + to_string(summary.median) +
                         " p90=" + to_string(summary.p90)};
    for (size_t index = 0; index < rows.size(); index += 1) {
        lines.push_back("RANK " + to_string(index + 1) + " id=" + rows[index].id +
                        " score=" + to_string(rows[index].score()) +
                        " band=" + rows[index].band());
    }
    return lines;
}

map<string, i64> metBandTable(const vector<Quest> &quests) {
    map<string, i64> table{{"easy", 0}, {"moderate", 0}, {"hard", 0}, {"brutal", 0}};
    for (const Quest &quest : quests) table[quest.band()] += 1;
    return table;
}
} // namespace engine
