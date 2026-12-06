#include "app.hpp"

string formatTrip(const Trip &trip) {
    string line = "TRIP " + trip.id + " " + trip.dest + " " + to_string(trip.year) +
                  " " + to_string(trip.days) + " " + to_string(trip.rating) +
                  " " + to_string(trip.cost);
    return line;
}

string parseFilter(const vector<string> &argv, string &mode, long long &value) {
    mode = "ALL";
    value = 0;
    if (argv.empty()) {
        return "";
    }
    if (argv.size() != 2) {
        return "ERR SYNTAX";
    }
    if (argv[0] != "YEAR" && argv[0] != "RATING") {
        return "ERR ARG";
    }
    long long parsed = 0;
    if (!parseIntStrict(argv[1], parsed)) {
        return "ERR SYNTAX";
    }
    if (argv[0] == "YEAR" && !inBounds("year", parsed)) {
        return "ERR DOMAIN";
    }
    if (argv[0] == "RATING" && !inBounds("rating", parsed)) {
        return "ERR DOMAIN";
    }
    mode = argv[0];
    value = parsed;
    return "";
}

static bool matchesTrip(const Trip &trip, const string &mode, long long value) {
    if (mode == "YEAR") {
        return trip.year == static_cast<int>(value);
    }
    if (mode == "RATING") {
        return trip.rating >= static_cast<int>(value);
    }
    return true;
}

vector<Trip> selectTrips(Store &store, const string &mode, long long value) {
    vector<Trip> chosen;
    vector<Trip> all = store.ordered();
    for (size_t i = 0; i < all.size(); i += 1) {
        if (matchesTrip(all[i], mode, value)) {
            chosen.push_back(all[i]);
        }
    }
    return chosen;
}

vector<string> renderList(Store &store, const string &mode, long long value) {
    vector<Trip> chosen = selectTrips(store, mode, value);
    vector<string> lines;
    lines.push_back("LIST " + to_string(chosen.size()));
    for (size_t i = 0; i < chosen.size(); i += 1) {
        lines.push_back(formatTrip(chosen[i]));
    }
    return lines;
}
