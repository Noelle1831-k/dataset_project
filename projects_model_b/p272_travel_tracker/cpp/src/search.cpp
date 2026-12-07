#include "common.hpp"
using namespace std;
using namespace engine;

static bool isSortKey(const string &key) {
    static const string keys[] = {"id", "dest", "year", "days", "cost", "rating", "photos", "activity"};
    for (const string &name : keys) if (key == name) return true;
    return false;
}

static bool tripLess(const Trip &left, const Trip &right, const string &key, bool descending) {
    bool differs = false;
    bool primary = false;
    if (key == "id" || key == "dest" || key == "activity") {
        const string &lv = key == "id" ? left.id : (key == "dest" ? left.dest : left.activity);
        const string &rv = key == "id" ? right.id : (key == "dest" ? right.dest : right.activity);
        differs = lv != rv;
        if (differs) primary = descending ? lv > rv : lv < rv;
    } else {
        i64 lv = key == "year" ? left.year : key == "days" ? left.days : key == "cost" ? left.cost
               : key == "rating" ? left.rating : left.photos;
        i64 rv = key == "year" ? right.year : key == "days" ? right.days : key == "cost" ? right.cost
               : key == "rating" ? right.rating : right.photos;
        differs = lv != rv;
        if (differs) primary = descending ? lv > rv : lv < rv;
    }
    if (!differs) return left.id < right.id;
    return primary;
}

Status engine::filterTrips(const vector<Trip> &trips, const map<string, string> &fields,
                           vector<Trip> &rows) {
    static const string allowed[] = {"activity", "status", "year", "min_rating", "max_rating",
        "min_days", "max_days", "max_cost", "sort", "order", "top"};
    for (const auto &entry : fields) {
        bool known = false;
        for (const string &name : allowed) if (entry.first == name) known = true;
        if (!known) return Status::BadArg;
    }
    if (fields.count("activity")) {
        bool valid = false;
        for (const char *name : kActivities) if (fields.at("activity") == name) valid = true;
        if (!valid) return Status::BadArg;
    }
    if (fields.count("status") && fields.at("status") != "past" && fields.at("status") != "future") {
        return Status::BadArg;
    }
    struct Bound { const char *name; i64 low; i64 high; };
    static const Bound bounds[] = {{"year", 1900, 2100}, {"min_rating", 0, 10000},
        {"max_rating", 0, 10000}, {"min_days", 1, 365}, {"max_days", 1, 365},
        {"max_cost", 0, 100000000}, {"top", 1, 100}};
    map<string, i64> limits;
    for (const Bound &bound : bounds) {
        auto found = fields.find(bound.name);
        if (found == fields.end()) continue;
        i64 value = 0;
        Status error;
        if (!parseInt(found->second, bound.low, bound.high, value, error)) return error;
        limits[bound.name] = value;
    }
    string sortKey = fields.count("sort") ? fields.at("sort") : "id";
    if (!isSortKey(sortKey)) return Status::BadArg;
    string order = fields.count("order") ? fields.at("order") : "asc";
    if (order != "asc" && order != "desc") return Status::BadArg;
    rows.clear();
    for (const Trip &trip : trips) {
        if (fields.count("activity") && trip.activity != fields.at("activity")) continue;
        if (fields.count("status") && tripStatus(trip) != fields.at("status")) continue;
        if (limits.count("year") && trip.year != limits.at("year")) continue;
        if (limits.count("min_rating") && trip.rating < limits.at("min_rating")) continue;
        if (limits.count("max_rating") && trip.rating > limits.at("max_rating")) continue;
        if (limits.count("min_days") && trip.days < limits.at("min_days")) continue;
        if (limits.count("max_days") && trip.days > limits.at("max_days")) continue;
        if (limits.count("max_cost") && trip.cost > limits.at("max_cost")) continue;
        rows.push_back(trip);
    }
    stable_sort(rows.begin(), rows.end(), [&sortKey, &order](const Trip &a, const Trip &b) {
        return tripLess(a, b, sortKey, order == "desc");
    });
    if (limits.count("top") && static_cast<size_t>(limits.at("top")) < rows.size()) {
        rows.resize(static_cast<size_t>(limits.at("top")));
    }
    return Status::Ok;
}

Status engine::leaderboard(const vector<Trip> &trips, const map<string, string> &fields,
                           string &metric, vector<Trip> &rows) {
    for (const auto &entry : fields) if (entry.first != "key" && entry.first != "top") return Status::BadArg;
    metric = fields.count("key") ? fields.at("key") : "rating";
    if (metric != "rating" && metric != "cost" && metric != "days" && metric != "photos") {
        return Status::BadArg;
    }
    i64 top = 10;
    if (fields.count("top")) {
        Status error;
        if (!parseInt(fields.at("top"), 1, 100, top, error)) return error;
    }
    rows = trips;
    stable_sort(rows.begin(), rows.end(), [&metric](const Trip &a, const Trip &b) {
        return tripLess(a, b, metric, true);
    });
    if (static_cast<size_t>(top) < rows.size()) rows.resize(static_cast<size_t>(top));
    return Status::Ok;
}
