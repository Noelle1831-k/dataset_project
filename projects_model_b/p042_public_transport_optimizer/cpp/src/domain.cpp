#include "common.hpp"
using namespace std;
using namespace engine;
const vector<string> engine::MODES = {"BUS", "METRO", "TRAM", "RAIL"};
const vector<string> engine::REGISTER_KEYS =
    {"id", "mode", "distance", "minutes", "fare", "transfers", "comfort"};
const vector<string> engine::UPDATE_KEYS =
    {"mode", "distance", "minutes", "fare", "transfers", "comfort"};
static int bounded(const Fields &fields, const string &key, int low, int high) {
    auto found = fields.find(key);
    if (found == fields.end()) throw Error("ERR_ARG");
    return lexInt(found->second, low, high);
}
static string modeValue(const Fields &fields) {
    string mode = lexMode(fields.at("mode"));
    if (find(MODES.begin(), MODES.end(), mode) == MODES.end()) throw Error("ERR_ARG");
    return mode;
}
Route engine::domCreate(const Fields &fields) {
    Route route;
    route.id = lexId(fields.at("id"));
    route.mode = modeValue(fields);
    route.distance = bounded(fields, "distance", 1, 1000);
    route.minutes = bounded(fields, "minutes", 1, 1440);
    route.fare = bounded(fields, "fare", 0, 100000);
    route.transfers = bounded(fields, "transfers", 0, 10);
    route.comfort = bounded(fields, "comfort", 0, 100);
    return route;
}
i64 engine::domScore(const Route &route) {
    i64 raw = 10000 - static_cast<i64>(route.distance) * 6
        - static_cast<i64>(route.minutes) * 4 - route.fare / 8
        - static_cast<i64>(route.transfers) * 250
        + static_cast<i64>(route.comfort) * 20;
    return max<i64>(0, min<i64>(20000, raw));
}
Route engine::domUpdate(const Route &route, const Fields &fields) {
    if (fields.empty()) throw Error("ERR_ARG");
    Route next = route;
    if (fields.count("mode") != 0) next.mode = modeValue(fields);
    next.distance = fields.count("distance") ? bounded(fields, "distance", 1, 1000) : next.distance;
    next.minutes = fields.count("minutes") ? bounded(fields, "minutes", 1, 1440) : next.minutes;
    next.fare = fields.count("fare") ? bounded(fields, "fare", 0, 100000) : next.fare;
    next.transfers = fields.count("transfers") ? bounded(fields, "transfers", 0, 10) : next.transfers;
    next.comfort = fields.count("comfort") ? bounded(fields, "comfort", 0, 100) : next.comfort;
    return next;
}
