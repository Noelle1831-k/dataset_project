#include "common.hpp"
namespace engine {
using namespace std;

namespace {
const set<string> kSummaryKeys = {"group", "tag"};

vector<Record> summary_records(const Registry& registry, const vector<string>& args) {
    const map<string, string> options = parse_options(args, kSummaryKeys);
    bool has_group = false;
    bool has_tag = false;
    string group;
    string tag;
    if (options.count("group")) {
        has_group = true;
        group = require_token(options.at("group"), Status::BadGroup);
    }
    if (options.count("tag")) {
        has_tag = true;
        tag = require_token(options.at("tag"), Status::BadTag);
    }
    vector<Record> records;
    for (const Record& record : registry.ordered()) {
        if (has_group && record.group != group) continue;
        if (has_tag && record.tag != tag) continue;
        records.push_back(record);
    }
    return records;
}
}

Stats numeric_stats(const vector<Record>& records) {
    Stats stats;
    vector<i64> values;
    for (const Record& record : records) values.push_back(record.value);
    sort(values.begin(), values.end());
    if (values.empty()) return stats;
    stats.count = static_cast<i64>(values.size());
    stats.min = values.front();
    stats.max = values.back();
    stats.range = stats.max - stats.min;
    stats.sum = 0;
    for (const i64 value : values) stats.sum += value;
    stats.mean = stats.sum / stats.count;
    const size_t middle = values.size() / 2;
    stats.median = values.size() % 2 ? values[middle]
        : (values[middle - 1] + values[middle]) / 2;
    map<i64, i64> counts;
    for (const i64 value : values) ++counts[value];
    i64 best = 0;
    for (const auto& entry : counts) {
        if (entry.second > best) {
            stats.mode = entry.first;
            best = entry.second;
        }
    }
    return stats;
}

MetricsService::MetricsService(const Registry& registry) : registry_(registry) {}

vector<string> MetricsService::summary_lines(const vector<string>& args) const {
    const vector<Record> records = summary_records(registry_, args);
    const Stats stats = numeric_stats(records);
    vector<string> lines = {"SUMMARY count=" + to_string(stats.count) +
        " min=" + to_string(stats.min) + " max=" + to_string(stats.max) +
        " range=" + to_string(stats.range) + " mean=" + to_string(stats.mean) +
        " median=" + to_string(stats.median) + " mode=" + to_string(stats.mode)};
    set<string> group_names;
    for (const Record& record : records) group_names.insert(record.group);
    for (const string& name : group_names) {
        vector<Record> subset;
        for (const Record& record : records) {
            if (record.group == name) subset.push_back(record);
        }
        const Stats group_stats = numeric_stats(subset);
        lines.push_back("GROUP name=" + name + " count=" + to_string(group_stats.count) +
            " mean=" + to_string(group_stats.mean) + " median=" + to_string(group_stats.median) +
            " mode=" + to_string(group_stats.mode));
    }
    set<string> tag_names;
    for (const Record& record : records) tag_names.insert(record.tag);
    for (const string& name : tag_names) {
        i64 count = 0;
        for (const Record& record : records) if (record.tag == name) ++count;
        const i64 share = records.empty() ? 0 : count * 10000 /
            static_cast<i64>(records.size());
        lines.push_back("TAG name=" + name + " count=" + to_string(count) +
                        " share_bp=" + to_string(share));
    }
    lines.push_back("END groups=" + to_string(group_names.size()) +
                    " tags=" + to_string(tag_names.size()));
    return lines;
}
}  // namespace engine
