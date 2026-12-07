#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const vector<string> KINDS = {"camera", "sensor", "gateway", "hub", "thermostat"};
const vector<string> STATUSES = {"active", "quarantined", "offline"};
const vector<string> SORTS = {"id", "score", "risk"};
const vector<string> ORDERS = {"asc", "desc"};

bool member(const vector<string>& values, const string& token) {
    return find(values.begin(), values.end(), token) != values.end();
}

bool matches(const Device& device, const FilterSpec& spec) {
    if (spec.kind.has_value() && device.kind != *spec.kind) return false;
    if (spec.status.has_value() && device.status != *spec.status) return false;
    return device.score >= spec.minScore && device.score <= spec.maxScore;
}

bool before(const Device& left, const Device& right, const FilterSpec& spec) {
    if (spec.sortKey == "id") {
        return spec.order == "desc" ? left.id > right.id : left.id < right.id;
    }
    const i64 leftValue = spec.sortKey == "score" ? left.score : left.risk;
    const i64 rightValue = spec.sortKey == "score" ? right.score : right.risk;
    if (leftValue != rightValue) {
        return spec.order == "desc" ? leftValue > rightValue : leftValue < rightValue;
    }
    return left.id < right.id;
}
}  // namespace

FilterSpec engine::parseFilter(const vector<string>& tokens) {
    const map<string, string> options = decodeOptions(tokens);
    const vector<string> allowed = {"class", "status", "min", "max", "sort", "order", "limit"};
    for (const auto& item : options) {
        if (!member(allowed, item.first)) throw CommandError("BAD_FILTER");
    }
    FilterSpec spec;
    if (options.count("class") != 0) {
        if (!member(KINDS, options.at("class"))) throw CommandError("BAD_FILTER");
        spec.kind = options.at("class");
    }
    if (options.count("status") != 0) {
        if (!member(STATUSES, options.at("status"))) throw CommandError("BAD_FILTER");
        spec.status = options.at("status");
    }
    if (options.count("min") != 0) {
        spec.minScore = decodeInteger(options.at("min"), 0, MAX_SCORE, "BAD_FILTER");
    }
    if (options.count("max") != 0) {
        spec.maxScore = decodeInteger(options.at("max"), 0, MAX_SCORE, "BAD_FILTER");
    }
    if (spec.minScore > spec.maxScore) throw CommandError("BAD_FILTER");
    if (options.count("sort") != 0) {
        if (!member(SORTS, options.at("sort"))) throw CommandError("BAD_FILTER");
        spec.sortKey = options.at("sort");
    }
    if (options.count("order") != 0) {
        if (!member(ORDERS, options.at("order"))) throw CommandError("BAD_FILTER");
        spec.order = options.at("order");
    }
    if (options.count("limit") != 0) {
        spec.limit = decodeInteger(options.at("limit"), 1, 50, "BAD_FILTER");
    }
    return spec;
}

vector<string> engine::handleFilter(const Registry& registry,
                                    const vector<string>& tokens) {
    const FilterSpec spec = parseFilter(tokens);
    vector<Device> matched;
    for (const Device& device : registry.all()) {
        if (matches(device, spec)) matched.push_back(device);
    }
    sort(matched.begin(), matched.end(),
         [&spec](const Device& left, const Device& right) { return before(left, right, spec); });
    vector<string> lines = {"OK FILTER count=" + to_string(matched.size())};
    for (size_t index = 0;
         index < matched.size() && static_cast<i64>(index) < spec.limit; ++index) {
        const Device& device = matched[index];
        lines.push_back("DEV id=" + device.id + " kind=" + device.kind +
                        " score=" + to_string(device.score) + " status=" + device.status +
                        " risk=" + to_string(device.risk) + " scans=" + to_string(device.scans));
    }
    return lines;
}
