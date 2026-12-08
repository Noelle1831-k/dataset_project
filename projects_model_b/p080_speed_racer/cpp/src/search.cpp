#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::srch_filter(Registry &registry,
                                   const map<string, string> &args) {
    vector<string> required;
    vector<string> optional = {"vehicle", "min_speed"};
    if (!lex_require_keys(args, required, optional)) return {"ERR SYNTAX"};
    string vehicle;
    i64 minSpeed = 0;
    bool hasVehicle = args.find("vehicle") != args.end();
    bool hasSpeed = args.find("min_speed") != args.end();
    if (hasVehicle) {
        vehicle = lex_choice(args.at("vehicle"), unordered_set<string>{
            "BOLT", "COMET", "TITAN"});
        if (vehicle.empty()) return {"ERR ARG"};
    }
    if (hasSpeed && !lex_parse_int(args.at("min_speed"), 0, 120, minSpeed)) {
        return {"ERR ARG"};
    }
    vector<string> rows;
    for (const Racer &racer : registry.all()) {
        auto effective = dom_effective(racer);
        if (hasVehicle && racer.vehicle != vehicle) continue;
        if (hasSpeed && effective[0] < minSpeed) continue;
        rows.push_back("ROW id=" + racer.id + " vehicle=" + racer.vehicle +
                       " speed=" + to_string(effective[0]) +
                       " accel=" + to_string(effective[1]) +
                       " handling=" + to_string(effective[2]) +
                       " points=" + to_string(racer.points));
    }
    vector<string> lines = {"FILTER count=" + to_string(rows.size())};
    lines.insert(lines.end(), rows.begin(), rows.end());
    return lines;
}

vector<string> engine::srch_leaderboard(Registry &registry, i64 top) {
    if (top < 1) return {"ERR ARG"};
    vector<Racer> entrants = registry.all();
    sort(entrants.begin(), entrants.end(), [](const Racer &left, const Racer &right) {
        if (left.points != right.points) return left.points > right.points;
        i64 leftBest = left.best_ms > 0 ? left.best_ms : 1000000000;
        i64 rightBest = right.best_ms > 0 ? right.best_ms : 1000000000;
        if (leftBest != rightBest) return leftBest < rightBest;
        return left.id < right.id;
    });
    size_t limit = min(static_cast<size_t>(top), entrants.size());
    vector<string> lines = {"LEADERBOARD top=" + to_string(top) +
                            " count=" + to_string(limit)};
    for (size_t index = 0; index < limit; ++index) {
        const Racer &racer = entrants[index];
        lines.push_back("LEAD rank=" + to_string(index + 1) + " id=" + racer.id +
                        " points=" + to_string(racer.points) +
                        " races=" + to_string(racer.races) +
                        " best_ms=" + to_string(racer.best_ms));
    }
    return lines;
}
