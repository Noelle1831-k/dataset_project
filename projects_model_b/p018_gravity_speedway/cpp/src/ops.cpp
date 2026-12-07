#include "common.hpp"
using namespace std;
using namespace engine;

static bool has_field(const map<string, string> &fields, const string &key) {
    return fields.find(key) != fields.end();
}

vector<string> Engine::register_racer(const map<string, string> &fields) {
    string error = validate_fields(fields, {"id", "craft", "accel", "handling"},
                                   {"id", "craft", "accel", "handling"});
    if (!error.empty()) {
        return {error};
    }
    string id = fields.at("id");
    string craft;
    i64 accel = 0;
    i64 handling = 0;
    if (!valid_identifier(id) || !canonical_choice(fields.at("craft"), craft_names(), craft) ||
        !parse_integer(fields.at("accel"), 1, 20, accel) ||
        !parse_integer(fields.at("handling"), 1, 20, handling)) {
        return {"ERR BAD_ARG"};
    }
    if (registry_.get(id) != nullptr) {
        return {"ERR DUPLICATE"};
    }
    journal_.record(registry_.snapshot());
    registry_.add(build_racer(id, craft, accel, handling));
    return {"OK REGISTER id=" + id + " craft=" + craft + " accel=" +
            to_string(accel) + " handling=" + to_string(handling)};
}

vector<string> Engine::run(const map<string, string> &fields) {
    string error = validate_fields(fields, {"id", "throttle", "steer"},
                                   {"id", "throttle", "steer"});
    if (!error.empty()) {
        return {error};
    }
    Racer *racer = registry_.get(fields.at("id"));
    i64 throttle = 0;
    i64 steer = 0;
    if (racer == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (!parse_integer(fields.at("throttle"), 1, 10, throttle) ||
        !parse_integer(fields.at("steer"), -5, 5, steer)) {
        return {"ERR BAD_ARG"};
    }
    if (racer->status == "FINISHED") {
        return {"ERR FINISHED"};
    }
    i64 cost = energy_cost(*racer, throttle, steer);
    if (cost > racer->energy) {
        return {"ERR ENERGY"};
    }
    journal_.record(registry_.snapshot());
    i64 gain = segment_gain(*racer, throttle, steer);
    racer->distance += gain;
    racer->energy -= cost;
    racer->runs += 1;
    racer->best_gain = max(racer->best_gain, gain);
    racer->status = status_for(racer->distance, racer->energy);
    return {"OK RUN id=" + racer->id + " gain=" + to_string(gain) +
            " distance=" + to_string(racer->distance) +
            " energy=" + to_string(racer->energy) + " status=" + racer->status};
}

vector<string> Engine::tune(const map<string, string> &fields) {
    string error = validate_fields(fields, {"id", "accel", "handling"}, {"id"});
    if (!error.empty()) {
        return {error};
    }
    if (!has_field(fields, "accel") && !has_field(fields, "handling")) {
        return {"ERR BAD_ARG"};
    }
    Racer *racer = registry_.get(fields.at("id"));
    i64 accel = 0;
    i64 handling = 0;
    bool accel_valid = !has_field(fields, "accel") ||
                       parse_integer(fields.at("accel"), 1, 20, accel);
    bool handling_valid = !has_field(fields, "handling") ||
                          parse_integer(fields.at("handling"), 1, 20, handling);
    if (racer == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (!accel_valid || !handling_valid) {
        return {"ERR BAD_ARG"};
    }
    if (racer->status == "FINISHED") {
        return {"ERR FINISHED"};
    }
    journal_.record(registry_.snapshot());
    if (has_field(fields, "accel")) {
        racer->accel = accel;
    }
    if (has_field(fields, "handling")) {
        racer->handling = handling;
    }
    return {"OK TUNE id=" + racer->id + " accel=" + to_string(racer->accel) +
            " handling=" + to_string(racer->handling)};
}

vector<string> Engine::rollback(const map<string, string> &fields) {
    string error = validate_fields(fields, {"n"}, {"n"});
    if (!error.empty()) {
        return {error};
    }
    i64 count = 0;
    if (!parse_integer(fields.at("n"), 1, 32, count)) {
        return {"ERR BAD_ARG"};
    }
    Registry target;
    if (!journal_.rollback(count, target)) {
        return {"ERR ROLLBACK"};
    }
    registry_.restore(target);
    return {"OK ROLLBACK n=" + to_string(count) + " remaining=" +
            to_string(journal_.depth()) + " racers=" + to_string(registry_.count())};
}

vector<string> Engine::filter(const map<string, string> &fields) {
    string error = validate_fields(fields, {"craft", "status"}, {});
    if (!error.empty()) {
        return {error};
    }
    string craft;
    string status;
    if (has_field(fields, "craft") &&
        !canonical_choice(fields.at("craft"), craft_names(), craft)) {
        return {"ERR BAD_ARG"};
    }
    if (has_field(fields, "status") &&
        !canonical_choice(fields.at("status"), status_names(), status)) {
        return {"ERR BAD_ARG"};
    }
    vector<const Racer *> found = filter_racers(registry_.sorted_all(), craft, status);
    vector<string> lines;
    for (const Racer *racer : found) {
        lines.push_back(render_racer(*racer));
    }
    lines.push_back("END FILTER count=" + to_string(found.size()));
    return lines;
}

vector<string> Engine::leaderboard(const map<string, string> &fields) {
    string error = validate_fields(fields, {"limit", "craft", "status", "stats"}, {});
    if (!error.empty()) {
        return {error};
    }
    i64 limit = 64;
    i64 stats = 0;
    if (has_field(fields, "limit") && !parse_integer(fields.at("limit"), 1, 64, limit)) {
        return {"ERR BAD_ARG"};
    }
    if (has_field(fields, "stats") && !parse_integer(fields.at("stats"), 0, 1, stats)) {
        return {"ERR BAD_ARG"};
    }
    string craft;
    string status;
    if (has_field(fields, "craft") &&
        !canonical_choice(fields.at("craft"), craft_names(), craft)) {
        return {"ERR BAD_ARG"};
    }
    if (has_field(fields, "status") &&
        !canonical_choice(fields.at("status"), status_names(), status)) {
        return {"ERR BAD_ARG"};
    }
    vector<const Racer *> matched = filter_racers(registry_.sorted_all(), craft, status);
    vector<const Racer *> ranked = rank_racers(matched, limit);
    vector<string> lines;
    for (size_t index = 0; index < ranked.size(); ++index) {
        const Racer *racer = ranked[index];
        lines.push_back("RANK position=" + to_string(index + 1) + " id=" + racer->id +
                        " distance=" + to_string(racer->distance) +
                        " best=" + to_string(racer->best_gain) +
                        " runs=" + to_string(racer->runs) + " status=" + racer->status);
    }
    if (stats == 1) {
        lines.push_back(render_stats(summarize(matched)));
    }
    lines.push_back("END LEADERBOARD count=" + to_string(matched.size()));
    return lines;
}
