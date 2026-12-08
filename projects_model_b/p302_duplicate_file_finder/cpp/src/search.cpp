#include "common.hpp"
using namespace std;
using namespace engine;

static const string PREFIX_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-";

FilterSpec engine::prepareFilter(const Fields &fields) {
    requireOnly(fields, {"min_size", "max_size", "name", "prefix", "hash", "limit"});
    FilterSpec spec;
    if (fields.count("min_size")) spec.low = parseUint(fields.at("min_size"), 0, MAX_SIZE);
    if (fields.count("max_size")) spec.high = parseUint(fields.at("max_size"), 0, MAX_SIZE);
    if (spec.low > spec.high) throw ProtocolError(Status::Range);
    if (fields.count("name")) { validateName(fields.at("name")); spec.name = fields.at("name"); }
    if (fields.count("prefix")) { checked(fields.at("prefix"), PREFIX_CHARS, 1, 16); spec.prefix = fields.at("prefix"); }
    if (fields.count("hash")) { validateHash(fields.at("hash")); spec.hash = fields.at("hash"); }
    if (fields.count("limit")) spec.limit = static_cast<size_t>(parseUint(fields.at("limit"), 1, MAX_LIMIT));
    return spec;
}

vector<FileRecord> engine::filterRecords(const vector<FileRecord> &records, const FilterSpec &spec) {
    vector<FileRecord> matched;
    for (const FileRecord &record : records) {
        if (record.size < spec.low || record.size > spec.high) continue;
        if (!spec.name.empty() && record.name != spec.name) continue;
        if (!spec.prefix.empty() && record.name.compare(0, spec.prefix.size(), spec.prefix) != 0) continue;
        if (!spec.hash.empty() && record.hash != spec.hash) continue;
        matched.push_back(record);
    }
    sort(matched.begin(), matched.end(), [](const FileRecord &a, const FileRecord &b) {
        if (a.size != b.size) return a.size > b.size;
        if (a.name != b.name) return a.name < b.name;
        return a.id < b.id;
    });
    return matched;
}

vector<Group> engine::buildGroups(const vector<FileRecord> &records) {
    unordered_map<string, vector<FileRecord>> buckets;
    for (const FileRecord &record : records) buckets[to_string(record.size) + ":" + record.hash].push_back(record);
    vector<Group> groups;
    for (auto &entry : buckets) {
        if (entry.second.size() < 2) continue;
        Group group;
        group.size = entry.second[0].size;
        group.hash = entry.second[0].hash;
        group.files = sortFiles(entry.second);
        group.count = static_cast<i64>(group.files.size());
        group.reclaim = group.size * (group.count - 1);
        group.keep = group.files[0].id;
        groups.push_back(group);
    }
    sort(groups.begin(), groups.end(), [](const Group &a, const Group &b) {
        if (a.reclaim != b.reclaim) return a.reclaim > b.reclaim;
        if (a.size != b.size) return a.size > b.size;
        return a.hash < b.hash;
    });
    return groups;
}

pair<i64, i64> engine::totals(const vector<Group> &groups) {
    i64 duplicates = 0;
    i64 reclaim = 0;
    for (const Group &group : groups) { duplicates += group.count - 1; reclaim += group.reclaim; }
    return {duplicates, reclaim};
}

vector<Group> engine::topGroups(const vector<Group> &groups, size_t top) {
    size_t end = min(top, groups.size());
    return vector<Group>(groups.begin(), groups.begin() + static_cast<long>(end));
}
