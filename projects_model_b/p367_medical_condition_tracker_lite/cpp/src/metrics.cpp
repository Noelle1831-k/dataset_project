#include "common.hpp"

#include <algorithm>
#include <map>

using namespace std;
using namespace engine;

vector<SymptomRollup> engine::symptom_rollup(const Condition &condition) {
    map<string, SymptomRollup> groups;
    for (const Symptom &item : condition.symptoms) {
        SymptomRollup &group = groups[item.name];
        group.name = item.name;
        group.count += 1;
        group.severity_sum += item.severity;
        group.minutes += item.minutes;
    }
    vector<SymptomRollup> rows;
    for (const auto &entry : groups) {
        rows.push_back(entry.second);
    }
    sort(rows.begin(), rows.end(), [](const SymptomRollup &left, const SymptomRollup &right) {
        if (left.count != right.count) {
            return left.count > right.count;
        }
        if (left.severity_sum != right.severity_sum) {
            return left.severity_sum > right.severity_sum;
        }
        return left.name < right.name;
    });
    if (rows.size() > 3) {
        rows.resize(3);
    }
    return rows;
}

vector<string> engine::report_all(const Registry &registry) {
    Totals totals = registry.totals();
    i64 average = totals.count == 0 ? 0 : totals.severity_sum * 100 / totals.count;
    vector<string> lines;
    lines.push_back("OK REPORT scope=ALL count=" + to_string(totals.count) + " logs=" +
                    to_string(totals.logs) + " minutes=" + to_string(totals.minutes) +
                    " avg_severity_x100=" + to_string(average) + " high=" +
                    to_string(totals.high) + " moderate=" + to_string(totals.moderate) +
                    " low=" + to_string(totals.low));
    vector<const Condition *> leaders = rank_burden(registry.all_records(), 3);
    for (size_t index = 0; index < leaders.size(); ++index) {
        const Condition *record = leaders[index];
        lines.push_back("TOP rank=" + to_string(index + 1) + " id=" + record->id + " burden=" +
                        to_string(burden(*record)) + " severity=" +
                        to_string(record->severity));
    }
    return lines;
}

vector<string> engine::report_condition(const Condition &condition) {
    vector<string> lines;
    lines.push_back("OK REPORT id=" + condition.id + " condition=" + condition.name +
                    " severity=" + to_string(condition.severity) + " duration=" +
                    to_string(condition.duration) + " updates=" + to_string(condition.updates) +
                    " logs=" + to_string(condition.symptoms.size()) + " avg_symptom_x100=" +
                    to_string(avg_symptom_x100(condition)) + " minutes=" +
                    to_string(symptom_minutes_sum(condition)) + " burden=" +
                    to_string(burden(condition)) + " band=" + band_for(condition.severity));
    vector<SymptomRollup> rows = symptom_rollup(condition);
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back("SYMPTOM rank=" + to_string(index + 1) + " name=" + rows[index].name +
                        " count=" + to_string(rows[index].count) + " severity_sum=" +
                        to_string(rows[index].severity_sum) + " minutes=" +
                        to_string(rows[index].minutes));
    }
    return lines;
}
