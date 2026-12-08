#include "common.hpp"
using namespace std;
using namespace engine;

const vector<string> engine::MODES = {"CAR", "BUS", "TRAIN", "BIKE", "WALK", "FERRY"};

i64 engine::mode_penalty(const string& mode) {
    if (mode == "CAR") return 500;
    if (mode == "BUS") return 200;
    if (mode == "TRAIN") return 100;
    if (mode == "WALK") return 50;
    if (mode == "FERRY") return 300;
    return 0;
}

i64 Route::score() const {
    i64 raw = 10000 - 4 * duration - cost / 50 - 180 * transfers - mode_penalty(mode);
    return max<i64>(0, min<i64>(10000, raw));
}

bool RouteUpdate::empty() const {
    return !has_distance && !has_duration && !has_cost && !has_transfers && !has_mode;
}

Status engine::parse_route(const vector<string>& tokens, Route& out) {
    if (tokens.size() != 8) return Status::Syntax;
    if (!lex_identifier(tokens[0]) || !lex_identifier(tokens[1]) ||
        !lex_identifier(tokens[2])) {
        return Status::BadArg;
    }
    bool valid_mode = false;
    for (const auto& mode : MODES) valid_mode = valid_mode || mode == tokens[6];
    if (!valid_mode) return Status::BadArg;
    Route route;
    route.id = tokens[0];
    route.origin = tokens[1];
    route.destination = tokens[2];
    route.mode = tokens[6];
    if (lex_integer(tokens[3], 1, 100000, route.distance) != Status::Ok ||
        lex_integer(tokens[4], 1, 100000, route.duration) != Status::Ok ||
        lex_integer(tokens[5], 0, 10000000, route.cost) != Status::Ok ||
        lex_integer(tokens[7], 0, 20, route.transfers) != Status::Ok) {
        return Status::BadArg;
    }
    out = route;
    return Status::Ok;
}

Status engine::parse_update(const vector<string>& tokens, string& id, RouteUpdate& out) {
    if (tokens.size() < 2 || !lex_identifier(tokens[0])) return Status::Syntax;
    RouteUpdate update;
    for (size_t i = 1; i < tokens.size(); ++i) {
        size_t split = tokens[i].find('=');
        if (split == string::npos || split == 0) return Status::BadArg;
        string key = tokens[i].substr(0, split);
        string raw = tokens[i].substr(split + 1);
        i64 value = 0;
        if (key == "distance") {
            if (update.has_distance || lex_integer(raw, 1, 100000, value) != Status::Ok) return Status::BadArg;
            update.has_distance = true; update.distance = value;
        } else if (key == "duration") {
            if (update.has_duration || lex_integer(raw, 1, 100000, value) != Status::Ok) return Status::BadArg;
            update.has_duration = true; update.duration = value;
        } else if (key == "cost") {
            if (update.has_cost || lex_integer(raw, 0, 10000000, value) != Status::Ok) return Status::BadArg;
            update.has_cost = true; update.cost = value;
        } else if (key == "transfers") {
            if (update.has_transfers || lex_integer(raw, 0, 20, value) != Status::Ok) return Status::BadArg;
            update.has_transfers = true; update.transfers = value;
        } else if (key == "mode") {
            bool valid = false;
            for (const auto& mode : MODES) valid = valid || mode == raw;
            if (update.has_mode || !valid) return Status::BadArg;
            update.has_mode = true; update.mode = raw;
        } else {
            return Status::BadArg;
        }
    }
    if (update.empty()) return Status::BadArg;
    id = tokens[0];
    out = update;
    return Status::Ok;
}

Route engine::apply_update(const Route& route, const RouteUpdate& fields) {
    Route fresh = route;
    if (fields.has_distance) fresh.distance = fields.distance;
    if (fields.has_duration) fresh.duration = fields.duration;
    if (fields.has_cost) fresh.cost = fields.cost;
    if (fields.has_transfers) fresh.transfers = fields.transfers;
    if (fields.has_mode) fresh.mode = fields.mode;
    return fresh;
}
