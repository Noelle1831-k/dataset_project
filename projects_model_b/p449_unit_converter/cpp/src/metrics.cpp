#include "common.hpp"
using namespace std;
using namespace engine;

string engine::metrics_stats(const vector<Record>& records) {
    const size_t count = records.size();
    i64 total_uses = 0;
    i64 factor_sum = 0;
    vector<i64> uses;
    for (const Record& record : records) {
        total_uses += record.uses;
        factor_sum += record.factor;
        uses.push_back(record.uses);
    }
    const i64 mean_factor = count == 0 ? 0 : factor_sum / static_cast<i64>(count);
    sort(uses.begin(), uses.end());
    const i64 median_uses = count == 0 ? 0 : uses[(count - 1) / 2];
    const i64 max_uses = count == 0 ? 0 : uses[count - 1];
    return "STATS count=" + to_string(count) + " total_uses=" + to_string(total_uses) +
           " mean_factor=" + to_string(mean_factor) + " median_uses=" +
           to_string(median_uses) + " max_uses=" + to_string(max_uses);
}

string engine::metrics_record(const Record& record) {
    return "ITEM id=" + record.id + " category=" + record.category +
           " from=" + record.from + " to=" + record.to +
           " factor=" + to_string(record.factor) +
           " offset=" + to_string(record.offset) +
           " uses=" + to_string(record.uses);
}

vector<string> engine::metrics_ranks(const vector<Record>& records) {
    vector<string> lines = {"TOP count=" + to_string(records.size())};
    for (size_t index = 0; index < records.size(); ++index) {
        const Record& record = records[index];
        lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + record.id +
                        " category=" + record.category +
                        " uses=" + to_string(record.uses));
    }
    return lines;
}
