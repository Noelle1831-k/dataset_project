#include "app.hpp"

// Read-only filtering, ordering and rendering of trip rows.

bool normalize_mode(const std::string &text, std::string &mode) {
    static const char *modes[] = {"ALL", "PAST", "FUTURE", "ACTIVE", "FLAGGED"};
    for (int i = 0; i < 5; i += 1) {
        if (text == modes[i]) {
            mode = modes[i];
            return true;
        }
    }
    return false;
}

bool matches(const Trip &trip, const std::string &mode) {
    if (mode == "ALL") {
        return true;
    }
    if (mode == "FLAGGED") {
        return is_flagged(trip);
    }
    return status_of(trip) == mode;
}

static bool row_less(const Trip *left, const Trip *right) {
    if (left->start != right->start) {
        return left->start < right->start;
    }
    if (left->end != right->end) {
        return left->end < right->end;
    }
    return left->id < right->id;
}

std::vector<const Trip *> select_trips(const Store &store, const std::string &mode) {
    std::vector<const Trip *> chosen;
    for (size_t i = 0; i < store.trips.size(); i += 1) {
        if (matches(store.trips[i], mode)) {
            chosen.push_back(&store.trips[i]);
        }
    }
    std::sort(chosen.begin(), chosen.end(), row_less);
    return chosen;
}

std::string format_trip(const Trip &trip) {
    std::string acts = "-";
    if (!trip.acts.empty()) {
        acts = "";
        for (size_t i = 0; i < trip.acts.size(); i += 1) {
            if (i > 0) {
                acts += ",";
            }
            acts += trip.acts[i];
        }
    }
    return "TRIP " + trip.id + " " + trip.dest + " " +
        std::to_string(trip.start) + " " + std::to_string(trip.end) + " " +
        status_of(trip) + " " + std::to_string(trip.budget) + " " +
        std::to_string(trip.score) + " " + std::to_string(trip.acts.size()) +
        " " + acts;
}

std::vector<std::string> render_list(Store &store, const std::string &mode) {
    std::vector<const Trip *> rows = select_trips(store, mode);
    std::vector<std::string> lines;
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(format_trip(*rows[i]));
    }
    lines.push_back("COUNT " + std::to_string(rows.size()));
    return lines;
}
