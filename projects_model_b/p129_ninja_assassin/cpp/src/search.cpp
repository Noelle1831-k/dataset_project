#include "common.hpp"
using namespace std;
using namespace engine;

static bool before_target(const Target& left, const Target& right, const string& metric, const string& order) {
    if (metric == "id") {
        if (left.id == right.id) return false;
        return order == "asc" ? left.id < right.id : left.id > right.id;
    }
    i64 left_value = 0, right_value = 0;
    if (metric == "threat") { left_value = left.threat; right_value = right.threat; }
    else if (metric == "stealth") { left_value = left.stealth; right_value = right.stealth; }
    else { left_value = left.bounty; right_value = right.bounty; }
    if (left_value != right_value) return order == "asc" ? left_value < right_value : left_value > right_value;
    return left.id < right.id;
}

static vector<Target> select_targets(const vector<Target>& targets, bool has_zone, const string& zone,
                                     bool has_min, i64 minimum, bool has_max, i64 maximum,
                                     bool has_status, const string& status) {
    vector<Target> rows;
    for (const Target& target : targets) {
        if (has_zone && target.zone != zone) continue;
        if (has_status && target.status != status) continue;
        if (has_min && target.threat < minimum) continue;
        if (has_max && target.threat > maximum) continue;
        rows.push_back(target);
    }
    return rows;
}

vector<string> engine::run_filter(const vector<Target>& targets, const TokenMap& tokens) {
    validate_keys(tokens, {}, {"zone", "min_threat", "max_threat", "status", "sort", "order", "limit"});
    bool has_zone = tokens.count("zone") != 0;
    bool has_status = tokens.count("status") != 0;
    bool has_min = tokens.count("min_threat") != 0;
    bool has_max = tokens.count("max_threat") != 0;
    string zone = has_zone ? parse_zone(tokens.at("zone")) : "";
    string status = has_status ? parse_choice(tokens.at("status"), {"ACTIVE", "NEUTRALIZED", "EVADED"}) : "";
    i64 minimum = has_min ? parse_uint(tokens.at("min_threat"), 0, 1000) : 0;
    i64 maximum = has_max ? parse_uint(tokens.at("max_threat"), 0, 1000) : 0;
    if (has_min && has_max && minimum > maximum) throw EngineError{"RANGE"};
    string metric = tokens.count("sort") ? parse_choice(tokens.at("sort"), {"ID", "THREAT", "STEALTH", "BOUNTY"}) : "ID";
    transform(metric.begin(), metric.end(), metric.begin(), ::tolower);
    string order = tokens.count("order") ? parse_choice(tokens.at("order"), {"ASC", "DESC"}) : "ASC";
    transform(order.begin(), order.end(), order.begin(), ::tolower);
    i64 limit = tokens.count("limit") ? parse_uint(tokens.at("limit"), 1, 1000) : 1000;
    vector<Target> rows = select_targets(targets, has_zone, zone, has_min, minimum, has_max, maximum, has_status, status);
    sort(rows.begin(), rows.end(), [&](const Target& left, const Target& right) {
        return before_target(left, right, metric, order);
    });
    if (static_cast<i64>(rows.size()) > limit) rows.resize(static_cast<size_t>(limit));
    vector<string> lines = {"FILTER count=" + to_string(rows.size())};
    for (const Target& target : rows) lines.push_back(canonical(target));
    return lines;
}

vector<string> engine::run_leaderboard(const vector<Target>& targets, const TokenMap& tokens) {
    validate_keys(tokens, {}, {"metric", "k"});
    string metric = tokens.count("metric") ? parse_choice(tokens.at("metric"), {"THREAT", "STEALTH", "BOUNTY"}) : "BOUNTY";
    transform(metric.begin(), metric.end(), metric.begin(), ::tolower);
    i64 k = tokens.count("k") ? parse_uint(tokens.at("k"), 1, 20) : 3;
    vector<Target> rows = targets;
    sort(rows.begin(), rows.end(), [&](const Target& left, const Target& right) {
        return before_target(left, right, metric, "desc");
    });
    if (static_cast<i64>(rows.size()) > k) rows.resize(static_cast<size_t>(k));
    vector<string> lines = {"LEADERBOARD metric=" + metric + " k=" + to_string(k)};
    for (size_t index = 0; index < rows.size(); ++index) {
        i64 value = metric == "threat" ? rows[index].threat : (metric == "stealth" ? rows[index].stealth : rows[index].bounty);
        lines.push_back("RANK " + to_string(index + 1) + " id=" + rows[index].id + " value=" + to_string(value));
    }
    return lines;
}
