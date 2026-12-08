#include "common.hpp"
using namespace std;
using namespace engine;

Stats engine::computeStats(const vector<FileRecord> &records, const vector<Group> &groups) {
    Stats stats;
    stats.files = static_cast<i64>(records.size());
    vector<i64> sizes;
    i64 total = 0;
    for (const FileRecord &record : records) { sizes.push_back(record.size); total += record.size; }
    sort(sizes.begin(), sizes.end());
    if (!sizes.empty()) stats.mean = total / stats.files;
    if (sizes.size() == 1) {
        stats.median = sizes[0];
        stats.p90 = sizes[0];
    } else if (!sizes.empty() && sizes.size() % 2 == 1) {
        stats.median = sizes[sizes.size() / 2];
        stats.p90 = sizes[((sizes.size() - 1) * 90) / 100];
    } else if (!sizes.empty()) {
        stats.median = (sizes[sizes.size() / 2 - 1] + sizes[sizes.size() / 2]) / 2;
        stats.p90 = sizes[((sizes.size() - 1) * 90) / 100];
    }
    for (i64 value : sizes) if (value > stats.mean * 2) ++stats.outliers;
    auto aggregate = totals(groups);
    stats.duplicates = aggregate.first;
    stats.reclaim = aggregate.second;
    stats.groups = static_cast<i64>(groups.size());
    if (stats.files > 0) stats.rate = (stats.duplicates * 10000) / stats.files;
    return stats;
}

pair<string, size_t> engine::prepareReport(const Fields &fields) {
    requireOnly(fields, {"mode", "top"});
    string mode = fields.count("mode") ? fields.at("mode") : "groups";
    if (mode != "groups" && mode != "stats") throw ProtocolError(Status::BadArg);
    size_t top = fields.count("top") ? static_cast<size_t>(parseUint(fields.at("top"), 1, MAX_TOP)) : 5;
    return {mode, top};
}

vector<string> engine::renderGroups(const vector<FileRecord> &records, size_t top) {
    vector<Group> groups = buildGroups(records);
    auto aggregate = totals(groups);
    vector<string> lines = {"REPORT groups=" + to_string(groups.size()) + " duplicates=" + to_string(aggregate.first) + " reclaim=" + to_string(aggregate.second)};
    for (const Group &group : topGroups(groups, top)) {
        lines.push_back("GROUP size=" + to_string(group.size) + " hash=" + group.hash + " count=" + to_string(group.count) + " reclaim=" + to_string(group.reclaim) + " keep=" + group.keep);
        for (const FileRecord &record : group.files) lines.push_back(fileLine(record));
    }
    return lines;
}

vector<string> engine::renderStats(const vector<FileRecord> &records) {
    vector<Group> groups = buildGroups(records);
    Stats stats = computeStats(records, groups);
    return {"STATS files=" + to_string(stats.files) + " groups=" + to_string(stats.groups) + " duplicates=" + to_string(stats.duplicates) + " reclaim=" + to_string(stats.reclaim) + " mean_size=" + to_string(stats.mean) + " median_size=" + to_string(stats.median) + " p90_size=" + to_string(stats.p90) + " outliers=" + to_string(stats.outliers) + " dup_rate_bp=" + to_string(stats.rate)};
}

vector<string> engine::renderFilter(const vector<FileRecord> &matches, size_t limit) {
    size_t shown = min(limit, matches.size());
    vector<string> lines = {"FILTER matched=" + to_string(matches.size()) + " shown=" + to_string(shown)};
    for (size_t i = 0; i < shown; ++i) lines.push_back(fileLine(matches[i], true));
    return lines;
}
