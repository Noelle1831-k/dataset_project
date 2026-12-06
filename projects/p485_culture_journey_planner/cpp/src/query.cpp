#include "app.hpp"

using namespace std;

struct QueryRow {
    int day;
    Site site;
};

static bool row_less(const QueryRow &left, const QueryRow &right) {
    if (left.day != right.day) {
        return left.day < right.day;
    }
    if (left.site.rating != right.site.rating) {
        return left.site.rating > right.site.rating;
    }
    return left.site.id < right.site.id;
}

static bool site_rating_less(const Site &left, const Site &right) {
    if (left.rating != right.rating) {
        return left.rating > right.rating;
    }
    return left.id < right.id;
}

vector<QueryRow> visit_rows(State &state, Trip &trip) {
    vector<QueryRow> rows;
    for (size_t i = 0; i < trip.visits.size(); ++i) {
        Site *site = state.find_site(trip.visits[i].site);
        if (site == nullptr) {
            continue;
        }
        QueryRow row;
        row.day = trip.visits[i].day;
        row.site = *site;
        rows.push_back(row);
    }
    for (size_t i = 1; i < rows.size(); ++i) {
        QueryRow key = rows[i];
        size_t j = i;
        while (j > 0 && row_less(key, rows[j - 1])) {
            rows[j] = rows[j - 1];
            --j;
        }
        rows[j] = key;
    }
    return rows;
}

string cmd_query(State &state, const vector<string> &parts) {
    if (parts.size() != 2) {
        return "ERR SYNTAX";
    }
    Trip *trip = state.find_trip(parts[1]);
    if (trip == nullptr) {
        return "ERR NO_TRIP";
    }
    string out = "TRIP " + trip->id + " " + trip->country + " " + to_string(trip->days) +
                 " " + to_string(state.spent(*trip)) + " " + to_string(state.visit_count(*trip));
    vector<QueryRow> rows = visit_rows(state, *trip);
    for (size_t i = 0; i < rows.size(); ++i) {
        const Site &site = rows[i].site;
        out += "\nV " + to_string(rows[i].day) + " " + site.id + " " + site.kind + " " +
               to_string(site.rating) + " " + to_string(site.fee) + " " + to_string(site.duration);
    }
    return out;
}

string cmd_find(State &state, const vector<string> &parts) {
    if (parts.size() != 5) {
        return "ERR SYNTAX";
    }
    const string &country = parts[1];
    const string &kind = parts[2];
    if (!valid_country(country)) {
        return "ERR ARG";
    }
    if (kind != "*" && !valid_kind(kind)) {
        return "ERR KIND";
    }
    int max_fee = 0;
    int min_rating = 0;
    if (!parse_int(parts[3], 0, 100000000, max_fee)) {
        return "ERR RANGE";
    }
    if (!parse_int(parts[4], 0, 10000, min_rating)) {
        return "ERR RANGE";
    }
    vector<Site> matched;
    for (size_t i = 0; i < state.sites.size(); ++i) {
        const Site &site = state.sites[i];
        if (site.country != country) {
            continue;
        }
        if (kind != "*" && site.kind != kind) {
            continue;
        }
        if (site.fee > max_fee || site.rating < min_rating) {
            continue;
        }
        matched.push_back(site);
    }
    for (size_t i = 1; i < matched.size(); ++i) {
        Site key = matched[i];
        size_t j = i;
        while (j > 0 && site_rating_less(key, matched[j - 1])) {
            matched[j] = matched[j - 1];
            --j;
        }
        matched[j] = key;
    }
    string out = "FIND " + to_string(matched.size());
    for (size_t i = 0; i < matched.size(); ++i) {
        const Site &site = matched[i];
        out += "\nF " + site.id + " " + to_string(site.rating) + " " + to_string(site.fee) +
               " " + to_string(site.duration);
    }
    return out;
}
