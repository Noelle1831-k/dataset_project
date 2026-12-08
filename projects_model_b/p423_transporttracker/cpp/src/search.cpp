#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool rank_less(const Vehicle &a, const Vehicle &b) {
    const i64 score_a = score_of(a);
    const i64 score_b = score_of(b);
    if (score_a != score_b) {
        return score_a > score_b;
    }
    if (a.delay_sec != b.delay_sec) {
        return a.delay_sec < b.delay_sec;
    }
    return a.vid < b.vid;
}

}  // namespace

FilterClause parse_filter(const vector<string> &tokens) {
    static const vector<string> keys{"mode", "status", "route", "min_score", "max_score"};
    const map<string, string> pairs = parse_pairs(tokens, keys, 1, 3);
    FilterClause clause;
    for (const auto &pair : pairs) {
        if (pair.first == "mode") {
            if (!valid_mode(pair.second)) {
                throw ProtocolError("ERR BADARG");
            }
            clause.mode = pair.second;
        } else if (pair.first == "status") {
            if (!valid_status(pair.second)) {
                throw ProtocolError("ERR BADARG");
            }
            clause.status = pair.second;
        } else if (pair.first == "route") {
            clause.route = parse_word(pair.second, 1, 16);
        } else if (pair.first == "min_score") {
            clause.has_min = true;
            clause.min_score = parse_int(pair.second, 0, kScoreBase);
        } else {
            clause.has_max = true;
            clause.max_score = parse_int(pair.second, 0, kScoreBase);
        }
    }
    return clause;
}

bool filter_matches(const Vehicle &vehicle, const FilterClause &clause) {
    if (!clause.mode.empty() && vehicle.mode != clause.mode) {
        return false;
    }
    if (!clause.route.empty() && vehicle.route != clause.route) {
        return false;
    }
    const i64 score = score_of(vehicle);
    if (clause.has_min && score < clause.min_score) {
        return false;
    }
    if (clause.has_max && score > clause.max_score) {
        return false;
    }
    if (!clause.status.empty() && status_of(vehicle) != clause.status) {
        return false;
    }
    return true;
}

vector<string> render_filter(const Registry &reg, const vector<string> &tokens) {
    const FilterClause clause = parse_filter(tokens);
    vector<string> hits;
    for (const string &vid : registry_ids(reg)) {
        const Vehicle *vehicle = registry_find(reg, vid);
        if (vehicle != nullptr && filter_matches(*vehicle, clause)) {
            hits.push_back(vid + " " + vehicle->mode + " " + vehicle->route + " " +
                           status_of(*vehicle) + " " + to_string(score_of(*vehicle)));
        }
    }
    vector<string> lines{"MATCH " + to_string(hits.size())};
    for (const string &hit : hits) {
        lines.push_back(hit);
    }
    return lines;
}

vector<string> render_leaderboard(const Registry &reg, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        throw ProtocolError("ERR SYNTAX");
    }
    const i64 limit = parse_int(tokens[0], kRankMin, kRankMax);
    if (reg.size() == 0) {
        throw ProtocolError("ERR EMPTY");
    }
    vector<Vehicle> ordered;
    for (const string &vid : registry_ids(reg)) {
        const Vehicle *vehicle = registry_find(reg, vid);
        if (vehicle != nullptr) {
            ordered.push_back(*vehicle);
        }
    }
    sort(ordered.begin(), ordered.end(), rank_less);
    vector<string> lines;
    i64 shown = 0;
    while (shown < limit && shown < static_cast<i64>(ordered.size())) {
        const Vehicle &vehicle = ordered[static_cast<size_t>(shown)];
        shown += 1;
        lines.push_back("RANK " + to_string(shown) + " " + vehicle.vid + " " +
                        vehicle.mode + " " + to_string(score_of(vehicle)));
    }
    return lines;
}

}  // namespace engine
