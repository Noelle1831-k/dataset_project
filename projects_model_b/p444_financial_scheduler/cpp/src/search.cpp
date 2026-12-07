#include "common.hpp"

using namespace std;

namespace engine {

static Status readEnum(const Pairs &pairs, const string &key,
                       const vector<string> &allowed, string &out) {
    if (!pairs.has(key)) return Status::Ok;
    if (!contains(allowed, pairs.at(key))) return Status::BadArg;
    out = pairs.at(key);
    return Status::Ok;
}

Status parseFilter(const Pairs &pairs, FilterConfig &config) {
    const vector<string> allowedKeys = {
        "kind", "cycle", "status", "min", "max", "sort", "order", "limit"};
    for (const auto &pair : pairs.values) {
        if (!contains(allowedKeys, pair.first)) return Status::Syntax;
    }
    vector<string> kindSet = {"any"};
    kindSet.insert(kindSet.end(), KINDS.begin(), KINDS.end());
    vector<string> cycleSet = {"any"};
    cycleSet.insert(cycleSet.end(), CYCLES.begin(), CYCLES.end());
    vector<string> statusSet = {"any"};
    statusSet.insert(statusSet.end(), STATUSES.begin(), STATUSES.end());
    Status code = readEnum(pairs, "kind", kindSet, config.kind);
    if (code != Status::Ok) return code;
    code = readEnum(pairs, "cycle", cycleSet, config.cycle);
    if (code != Status::Ok) return code;
    code = readEnum(pairs, "status", statusSet, config.status);
    if (code != Status::Ok) return code;
    code = readEnum(pairs, "sort", {"id", "amount", "day", "name"}, config.sortKey);
    if (code != Status::Ok) return code;
    code = readEnum(pairs, "order", {"asc", "desc"}, config.order);
    if (code != Status::Ok) return code;
    for (const string &key : {"min", "max", "limit"}) {
        if (!pairs.has(key)) continue;
        i64 value = 0;
        code = decodeInt(pairs.at(key), value);
        if (code != Status::Ok) return code;
        if (key == "min") config.minAmount = value;
        else if (key == "max") config.maxAmount = value;
        else config.limit = value;
    }
    if (config.limit < 0 || config.limit > MAX_LIMIT) return Status::Range;
    return Status::Ok;
}

bool matchesFilter(const Entry &entry, const FilterConfig &config) {
    if (config.kind != "any" && entry.kind != config.kind) return false;
    if (config.cycle != "any" && entry.cycle != config.cycle) return false;
    if (config.status != "any" && entry.status != config.status) return false;
    return config.minAmount <= entry.amount && entry.amount <= config.maxAmount;
}

static int comparePrimary(const Entry &left, const Entry &right, const string &sortKey) {
    if (sortKey == "amount") {
        if (left.amount < right.amount) return -1;
        if (left.amount > right.amount) return 1;
        return 0;
    }
    if (sortKey == "day") {
        if (left.day < right.day) return -1;
        if (left.day > right.day) return 1;
        return 0;
    }
    const string &lhs = sortKey == "name" ? left.name : left.entryId;
    const string &rhs = sortKey == "name" ? right.name : right.entryId;
    if (lhs < rhs) return -1;
    if (lhs > rhs) return 1;
    return 0;
}

Status applyFilter(Registry &registry, const Pairs &pairs, vector<string> &lines) {
    FilterConfig config;
    Status code = parseFilter(pairs, config);
    if (code != Status::Ok) return code;
    vector<Entry> found;
    for (const Entry &entry : registry.entries()) {
        if (matchesFilter(entry, config)) found.push_back(entry);
    }
    sort(found.begin(), found.end(), [&config](const Entry &left, const Entry &right) {
        int primary = comparePrimary(left, right, config.sortKey);
        if (primary != 0) return config.order == "desc" ? primary > 0 : primary < 0;
        if (left.day != right.day) return left.day < right.day;
        return left.entryId < right.entryId;
    });
    size_t shown = found.size();
    if (config.limit > 0 && static_cast<size_t>(config.limit) < shown) {
        shown = static_cast<size_t>(config.limit);
    }
    lines.clear();
    lines.push_back("COUNT " + to_string(found.size()));
    lines.push_back("ROWS " + to_string(shown));
    for (size_t index = 0; index < shown; index += 1) {
        lines.push_back(renderEntry(found[index]));
    }
    return Status::Ok;
}

Status leaderboard(Registry &registry, const Pairs &pairs, vector<string> &lines) {
    const vector<string> allowedKeys = {"k", "kind"};
    for (const auto &pair : pairs.values) {
        if (!contains(allowedKeys, pair.first)) return Status::Syntax;
    }
    if (!pairs.has("k")) return Status::BadArg;
    i64 top = 0;
    Status code = decodeInt(pairs.at("k"), top);
    if (code != Status::Ok) return code;
    if (top < 1 || top > MAX_TOP) return Status::Range;
    string kind = KIND_EXPENSE;
    code = readEnum(pairs, "kind", KINDS, kind);
    if (code != Status::Ok) return code;
    if (registry.count() == 0) return Status::Empty;
    vector<Entry> found;
    for (const Entry &entry : registry.entries()) {
        if (entry.status == STATUS_ACTIVE && entry.kind == kind) found.push_back(entry);
    }
    sort(found.begin(), found.end(), [](const Entry &left, const Entry &right) {
        if (left.amount != right.amount) return left.amount > right.amount;
        if (left.day != right.day) return left.day < right.day;
        return left.entryId < right.entryId;
    });
    size_t shown = found.size();
    if (static_cast<size_t>(top) < shown) shown = static_cast<size_t>(top);
    lines.clear();
    lines.push_back("TOP " + to_string(shown));
    for (size_t index = 0; index < shown; index += 1) {
        const Entry &entry = found[index];
        lines.push_back("RANK " + to_string(index + 1) + " id=" + entry.entryId +
                        " amount=" + to_string(entry.amount) +
                        " day=" + to_string(entry.day));
    }
    return Status::Ok;
}

} // namespace engine
