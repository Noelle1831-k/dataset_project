#include "common.hpp"
using namespace std;
using namespace engine;

const char *const engine::kActivities[5] = {"beach", "city", "nature", "food", "culture"};
const char *const engine::kTripFields[8] = {"id", "dest", "year", "days", "cost", "rating", "activity", "photos"};

static bool isActivity(const string &value) {
    for (const char *activity : kActivities) if (value == activity) return true;
    return false;
}

static Status checkValues(map<string, string> &values, Trip &trip) {
    Status error;
    string ident;
    if (!parseWord(values["id"], 24, ident, error)) return error;
    string dest;
    if (!parseWord(values["dest"], 24, dest, error)) return error;
    i64 year = 0;
    if (!parseInt(values["year"], 1900, 2100, year, error)) return error;
    i64 days = 0;
    if (!parseInt(values["days"], 1, 365, days, error)) return error;
    i64 cost = 0;
    if (!parseInt(values["cost"], 0, 100000000, cost, error)) return error;
    i64 rating = 0;
    if (!parseInt(values["rating"], 0, 10000, rating, error)) return error;
    if (!isActivity(values["activity"])) return Status::BadArg;
    i64 photos = 0;
    if (!parseInt(values.count("photos") ? values["photos"] : "0", 0, 999, photos, error)) return error;
    trip = Trip{ident, dest, year, days, cost, rating, values["activity"], photos};
    return Status::Ok;
}

Status engine::buildTrip(const map<string, string> &fields, Trip &trip) {
    for (const char *name : kTripFields) {
        if (string(name) != "photos" && fields.find(name) == fields.end()) return Status::MissingArg;
    }
    for (const auto &entry : fields) {
        bool allowed = false;
        for (const char *name : kTripFields) if (entry.first == name) allowed = true;
        if (!allowed) return Status::BadArg;
    }
    map<string, string> values = fields;
    return checkValues(values, trip);
}

Status engine::applyChanges(const Trip &trip, const map<string, string> &fields, Trip &updated) {
    if (fields.empty()) return Status::MissingArg;
    static const string allowed[] = {"dest", "year", "days", "cost", "rating", "activity", "photos"};
    for (const auto &entry : fields) {
        bool known = false;
        for (const string &name : allowed) if (entry.first == name) known = true;
        if (!known) return Status::BadArg;
    }
    map<string, string> values = {
        {"id", trip.id}, {"dest", trip.dest}, {"year", to_string(trip.year)},
        {"days", to_string(trip.days)}, {"cost", to_string(trip.cost)},
        {"rating", to_string(trip.rating)}, {"activity", trip.activity},
        {"photos", to_string(trip.photos)}
    };
    for (const auto &entry : fields) values[entry.first] = entry.second;
    return checkValues(values, updated);
}

string engine::tripStatus(const Trip &trip) {
    return trip.year < 2026 ? "past" : "future";
}
