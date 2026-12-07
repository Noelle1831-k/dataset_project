#include "common.hpp"

using namespace std;
using namespace engine;

Result engine::search_filter(OperationEngine& engine, const map<string, string>& args) {
    Result result;
    if (!engine.world().ready) {
        result.err = "INIT";
        return result;
    }
    result.err = lex_reject(args, {"team", "min_power", "max_power", "claimed"});
    if (!result.err.empty()) {
        return result;
    }
    bool has_team = lex_has(args, "team");
    string team;
    if (has_team && !lex_parse_team(args.at("team"), team)) {
        result.err = "ARG";
        return result;
    }
    bool ok_low = false, ok_high = false;
    const i64 low = lex_parse_int(lex_value(args, "min_power", "0"), 0, 10000, ok_low);
    const i64 high = lex_parse_int(lex_value(args, "max_power", "10000"), 0, 10000, ok_high);
    if (!ok_low || !ok_high || low > high) {
        result.err = "ARG";
        return result;
    }
    bool has_claimed = lex_has(args, "claimed");
    i64 claimed = 0;
    if (has_claimed) {
        const string value = args.at("claimed");
        if (value == "0") {
            claimed = 0;
        } else if (value == "1") {
            claimed = 1;
        } else {
            result.err = "ARG";
            return result;
        }
    }
    vector<Unit> matches;
    for (const Unit& unit : engine.registry().ordered()) {
        if (has_team && unit.team != team) {
            continue;
        }
        if (unit.power < low || unit.power > high) {
            continue;
        }
        if (has_claimed && unit.claimed != claimed) {
            continue;
        }
        matches.push_back(unit);
    }
    result.lines.push_back("FILTER " + to_string(matches.size()));
    for (const Unit& unit : matches) {
        result.lines.push_back("MATCH " + unit.uid + " " + unit.team + " " +
                               to_string(unit.r) + " " + to_string(unit.c) + " " +
                               to_string(unit.power) + " " + to_string(unit.claimed) + " " +
                               to_string(engine.score_of(unit)));
    }
    return result;
}

Result engine::search_rank(OperationEngine& engine, const map<string, string>& args) {
    Result result;
    if (!engine.world().ready) {
        result.err = "INIT";
        return result;
    }
    result.err = lex_reject(args, {"k"});
    if (!result.err.empty()) {
        return result;
    }
    bool ok = false;
    const i64 k = lex_parse_int(lex_value(args, "k", "3"), 1, 20, ok);
    if (!ok) {
        result.err = "ARG";
        return result;
    }
    vector<Unit> units = engine.registry().ordered();
    sort(units.begin(), units.end(), [&engine](const Unit& left, const Unit& right) {
        const i64 left_score = engine.score_of(left);
        const i64 right_score = engine.score_of(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        if (left.power != right.power) {
            return left.power > right.power;
        }
        return left.uid < right.uid;
    });
    const size_t take = min(units.size(), static_cast<size_t>(k));
    result.lines.push_back("RANK " + to_string(take));
    for (size_t index = 0; index < take; ++index) {
        const Unit& unit = units[index];
        result.lines.push_back("RANK " + to_string(index + 1) + " " + unit.uid + " " +
                               to_string(engine.score_of(unit)) + " " + unit.team);
    }
    return result;
}
