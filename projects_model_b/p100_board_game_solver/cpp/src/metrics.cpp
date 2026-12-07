#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::metrics_median(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    return values[(values.size() - 1) / 2];
}

Result engine::metrics_report(OperationEngine& engine,
                              const map<string, string>& args) {
    Result result;
    if (!engine.world().ready) {
        result.err = "INIT";
        return result;
    }
    if (!args.empty()) {
        result.err = "ARG";
        return result;
    }
    vector<Unit> units = engine.registry().ordered();
    vector<i64> powers;
    i64 total = 0;
    i64 claimed = 0;
    i64 maximum = 0;
    for (const Unit& unit : units) {
        powers.push_back(unit.power);
        total += unit.power;
        if (unit.claimed != 0) {
            claimed += 1;
        }
        if (unit.power > maximum) {
            maximum = unit.power;
        }
    }
    const size_t count = units.size();
    const i64 average = count > 0 ? total / static_cast<i64>(count) : 0;
    result.lines.push_back("REPORT tick=" + to_string(engine.world().tick) +
                           " units=" + to_string(count) + " claimed=" + to_string(claimed) +
                           " energy=" + to_string(engine.world().energy) +
                           " avg=" + to_string(average) +
                           " median=" + to_string(metrics_median(powers)) +
                           " max=" + to_string(maximum));
    return result;
}

Result engine::metrics_unit_report(OperationEngine& engine,
                                   const map<string, string>& args) {
    Result result;
    result.err = lex_reject(args, {"id"});
    if (!result.err.empty()) {
        return result;
    }
    string uid;
    if (!lex_parse_word(lex_value(args, "id", ""), uid)) {
        result.err = "ARG";
        return result;
    }
    const Unit* unit = engine.registry().get(uid);
    if (unit == nullptr) {
        result.err = "NOTFOUND";
        return result;
    }
    result.lines.push_back("REPORT " + unit->uid + " team=" + unit->team +
                           " r=" + to_string(unit->r) + " c=" + to_string(unit->c) +
                           " power=" + to_string(unit->power) +
                           " cost=" + to_string(unit->cost) +
                           " moves=" + to_string(unit->moves) +
                           " claimed=" + to_string(unit->claimed) +
                           " score=" + to_string(engine.score_of(*unit)));
    return result;
}
