#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool missing_key(const map<string, string>& values, const vector<string>& required) {
    for (const string& key : required) {
        if (values.find(key) == values.end()) {
            return true;
        }
    }
    return false;
}

bool bounds_ok(i64 value, i64 limit) {
    return value >= 0 && value <= limit;
}

}  // namespace

Result engine::op_register(Registry& reg, Journal& jrn, const Pairs& pairs) {
    const vector<string> allowed = {"match", "sport", "home", "away"};
    string bad = reject_unknown_keys(pairs.values, allowed);
    if (!bad.empty()) {
        return fail(bad);
    }
    if (missing_key(pairs.values, allowed)) {
        return fail("MISSING_FIELD");
    }
    if (!valid_id(pairs.values.at("match"))) {
        return fail("BAD_ARG");
    }
    string sport = normalize_word(pairs.values.at("sport"));
    string home = normalize_word(pairs.values.at("home"));
    string away = normalize_word(pairs.values.at("away"));
    if (!valid_word(sport) || !valid_word(home) || !valid_word(away)) {
        return fail("BAD_ARG");
    }
    string match_id = normalize_id(pairs.values.at("match"));
    if (reg.has(match_id)) {
        return fail("DUPLICATE_ID");
    }
    jrn.push(reg.snapshot_of(match_id));
    reg.add(build_match(match_id, sport, home, away));
    return success({"OK REGISTERED " + match_id + " sport=" + sport +
                    " home=" + home + " away=" + away});
}

Result engine::op_record(Registry& reg, Journal& jrn, const Pairs& pairs) {
    const vector<string> allowed = {"match", "goals", "assists", "minutes"};
    string bad = reject_unknown_keys(pairs.values, allowed);
    if (!bad.empty()) {
        return fail(bad);
    }
    if (missing_key(pairs.values, allowed)) {
        return fail("MISSING_FIELD");
    }
    if (!valid_id(pairs.values.at("match"))) {
        return fail("BAD_ARG");
    }
    map<string, i64> values;
    for (const string& field : metric_fields()) {
        i64 decoded = 0;
        if (!decode_int(pairs.values.at(field), decoded)) {
            return fail("BAD_INT");
        }
        if (!bounds_ok(decoded, metric_limit(field))) {
            return fail("RANGE");
        }
        values[field] = decoded;
    }
    string match_id = normalize_id(pairs.values.at("match"));
    Match* match = reg.get(match_id);
    if (match == nullptr) {
        return fail("NOT_FOUND");
    }
    if (match->recorded) {
        return fail("STATE_CONFLICT");
    }
    jrn.push(reg.snapshot_of(match_id));
    for (const string& field : metric_fields()) {
        apply_metric(*match, field, values[field]);
    }
    i64 score = performance_score(*match);
    return success({"OK RECORDED " + match_id + " goals=" +
                    std::to_string(values["goals"]) + " assists=" +
                    std::to_string(values["assists"]) + " minutes=" +
                    std::to_string(values["minutes"]) + " score=" +
                    std::to_string(score)});
}

Result engine::op_update(Registry& reg, Journal& jrn, const Pairs& pairs) {
    const vector<string> allowed = {"match", "field", "value", "mode"};
    string bad = reject_unknown_keys(pairs.values, allowed);
    if (!bad.empty()) {
        return fail(bad);
    }
    if (missing_key(pairs.values, vector<string>{"match", "field", "value"})) {
        return fail("MISSING_FIELD");
    }
    if (!valid_id(pairs.values.at("match"))) {
        return fail("BAD_ARG");
    }
    string field = normalize_word(pairs.values.at("field"));
    if (std::find(metric_fields().begin(), metric_fields().end(), field) ==
        metric_fields().end()) {
        return fail("UNKNOWN_FIELD");
    }
    i64 value = 0;
    if (!decode_int(pairs.values.at("value"), value)) {
        return fail("BAD_INT");
    }
    string mode = "set";
    auto mode_it = pairs.values.find("mode");
    if (mode_it != pairs.values.end()) {
        mode = normalize_word(mode_it->second);
    }
    if (mode != "set" && mode != "delta") {
        return fail("BAD_ARG");
    }
    string match_id = normalize_id(pairs.values.at("match"));
    Match* match = reg.get(match_id);
    if (match == nullptr) {
        return fail("NOT_FOUND");
    }
    if (!match->recorded) {
        return fail("STATE_CONFLICT");
    }
    i64 limit = metric_limit(field);
    i64 current = field_value(*match, field);
    i64 next = mode == "delta" ? current + value : value;
    if (!bounds_ok(next, limit)) {
        return fail("RANGE");
    }
    jrn.push(reg.snapshot_of(match_id));
    apply_metric(*match, field, next);
    i64 score = performance_score(*match);
    return success({"OK UPDATED " + match_id + " " + field + "=" +
                    std::to_string(next) + " score=" + std::to_string(score)});
}

Result engine::op_remove(Registry& reg, Journal& jrn, const Pairs& pairs) {
    const vector<string> allowed = {"match"};
    string bad = reject_unknown_keys(pairs.values, allowed);
    if (!bad.empty()) {
        return fail(bad);
    }
    if (missing_key(pairs.values, allowed)) {
        return fail("MISSING_FIELD");
    }
    if (!valid_id(pairs.values.at("match"))) {
        return fail("BAD_ARG");
    }
    string match_id = normalize_id(pairs.values.at("match"));
    if (!reg.has(match_id)) {
        return fail("NOT_FOUND");
    }
    jrn.push(reg.snapshot_of(match_id));
    reg.remove(match_id);
    return success({"OK REMOVED " + match_id});
}
