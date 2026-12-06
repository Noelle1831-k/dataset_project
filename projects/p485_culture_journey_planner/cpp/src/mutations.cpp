#include "app.hpp"

using namespace std;

string cmd_add_site(State &state, const vector<string> &parts) {
    if (parts.size() != 7) {
        return "ERR SYNTAX";
    }
    const string &site_id = parts[1];
    const string &country = parts[2];
    const string &kind = parts[3];
    if (!valid_id(site_id)) {
        return "ERR ARG";
    }
    if (!valid_country(country)) {
        return "ERR ARG";
    }
    if (!valid_kind(kind)) {
        return "ERR KIND";
    }
    int rating = 0;
    int fee = 0;
    int duration = 0;
    if (!parse_int(parts[4], 0, 10000, rating)) {
        return "ERR RANGE";
    }
    if (!parse_int(parts[5], 0, 1000000, fee)) {
        return "ERR RANGE";
    }
    if (!parse_int(parts[6], 1, 100000, duration)) {
        return "ERR RANGE";
    }
    if (state.find_site(site_id) != nullptr) {
        return "ERR DUP_ID";
    }
    if ((int)state.sites.size() >= MAX_SITES) {
        return "ERR LIMIT";
    }
    Site record;
    record.id = site_id;
    record.country = country;
    record.kind = kind;
    record.rating = rating;
    record.fee = fee;
    record.duration = duration;
    state.add_site(record);
    HistoryEntry entry;
    entry.action = "ADD_SITE";
    entry.site = site_id;
    state.record(entry);
    return "OK SITE " + site_id;
}

string cmd_add_trip(State &state, const vector<string> &parts) {
    if (parts.size() != 6) {
        return "ERR SYNTAX";
    }
    const string &trip_id = parts[1];
    const string &country = parts[2];
    if (!valid_id(trip_id)) {
        return "ERR ARG";
    }
    if (!valid_country(country)) {
        return "ERR ARG";
    }
    int start_day = 0;
    int days = 0;
    int budget = 0;
    if (!parse_int(parts[3], 0, 36500, start_day)) {
        return "ERR RANGE";
    }
    if (!parse_int(parts[4], 1, 60, days)) {
        return "ERR RANGE";
    }
    if (!parse_int(parts[5], 0, 100000000, budget)) {
        return "ERR RANGE";
    }
    if (state.find_trip(trip_id) != nullptr) {
        return "ERR DUP_ID";
    }
    if ((int)state.trips.size() >= MAX_TRIPS) {
        return "ERR LIMIT";
    }
    Trip record;
    record.id = trip_id;
    record.country = country;
    record.start = start_day;
    record.days = days;
    record.budget = budget;
    state.add_trip(record);
    HistoryEntry entry;
    entry.action = "ADD_TRIP";
    entry.trip = trip_id;
    state.record(entry);
    return "OK TRIP " + trip_id;
}

string cmd_plan(State &state, const vector<string> &parts) {
    if (parts.size() != 4) {
        return "ERR SYNTAX";
    }
    Trip *trip = state.find_trip(parts[1]);
    if (trip == nullptr) {
        return "ERR NO_TRIP";
    }
    Site *site = state.find_site(parts[2]);
    if (site == nullptr) {
        return "ERR NO_SITE";
    }
    int day = 0;
    if (!parse_int(parts[3], 0, 59, day)) {
        return "ERR RANGE";
    }
    if (site->country != trip->country) {
        return "ERR COUNTRY";
    }
    if (day >= trip->days) {
        return "ERR DAY";
    }
    if (state.find_visit(*trip, site->id) != nullptr) {
        return "ERR DUP_VISIT";
    }
    if (state.visit_count(*trip) >= MAX_VISITS) {
        return "ERR LIMIT";
    }
    int load = state.day_load(*trip, day);
    if (load + site->duration > 480) {
        return "ERR FULL";
    }
    int spent = state.spent(*trip);
    if (spent + site->fee > trip->budget) {
        return "ERR BUDGET";
    }
    Visit visit;
    visit.site = site->id;
    visit.day = day;
    trip->visits.push_back(visit);
    HistoryEntry entry;
    entry.action = "PLAN";
    entry.trip = trip->id;
    entry.site = site->id;
    entry.day = day;
    state.record(entry);
    return "OK " + to_string(state.visit_count(*trip)) + " " + to_string(state.spent(*trip));
}

string cmd_unplan(State &state, const vector<string> &parts) {
    if (parts.size() != 3) {
        return "ERR SYNTAX";
    }
    Trip *trip = state.find_trip(parts[1]);
    if (trip == nullptr) {
        return "ERR NO_TRIP";
    }
    Visit *visit = state.find_visit(*trip, parts[2]);
    if (visit == nullptr) {
        return "ERR NO_VISIT";
    }
    int day = visit->day;
    for (size_t i = 0; i < trip->visits.size(); ++i) {
        if (trip->visits[i].site == parts[2]) {
            trip->visits.erase(trip->visits.begin() + (long)i);
            break;
        }
    }
    HistoryEntry entry;
    entry.action = "UNPLAN";
    entry.trip = trip->id;
    entry.site = parts[2];
    entry.day = day;
    state.record(entry);
    return "OK " + to_string(state.visit_count(*trip)) + " " + to_string(state.spent(*trip));
}

string cmd_rate(State &state, const vector<string> &parts) {
    if (parts.size() != 3) {
        return "ERR SYNTAX";
    }
    Site *site = state.find_site(parts[1]);
    if (site == nullptr) {
        return "ERR NO_SITE";
    }
    int rating = 0;
    if (!parse_int(parts[2], 0, 10000, rating)) {
        return "ERR RANGE";
    }
    HistoryEntry entry;
    entry.action = "RATE";
    entry.site = site->id;
    entry.old_rating = site->rating;
    state.record(entry);
    site->rating = rating;
    return "OK " + to_string(rating);
}
