#include "app.hpp"

static int const PLAN_EPOCH = 2026;

int distinctYears(const vector<Trip> &trips) {
    vector<int> years;
    for (size_t i = 0; i < trips.size(); i += 1) {
        years.push_back(trips[i].year);
    }
    sort(years.begin(), years.end());
    int count = 0;
    bool hasPrevious = false;
    int previous = 0;
    for (size_t i = 0; i < years.size(); i += 1) {
        if (!hasPrevious || years[i] != previous) {
            count += 1;
            previous = years[i];
            hasPrevious = true;
        }
    }
    return count;
}

int medianRating(const vector<Trip> &trips) {
    if (trips.empty()) {
        return 0;
    }
    vector<int> ratings;
    for (size_t i = 0; i < trips.size(); i += 1) {
        ratings.push_back(trips[i].rating);
    }
    sort(ratings.begin(), ratings.end());
    size_t index = (ratings.size() - 1) / 2;
    return ratings[index];
}

bool bestTrip(const vector<Trip> &trips, Trip &out) {
    if (trips.empty()) {
        return false;
    }
    Trip winner = trips[0];
    for (size_t i = 1; i < trips.size(); i += 1) {
        long long tripScore = score(trips[i]);
        long long winnerScore = score(winner);
        if (tripScore > winnerScore) {
            winner = trips[i];
        } else if (tripScore == winnerScore && trips[i].id < winner.id) {
            winner = trips[i];
        }
    }
    out = winner;
    return true;
}

string renderStats(Store &store) {
    vector<Trip> trips = store.ordered();
    long long totalDays = 0;
    long long totalCost = 0;
    long long totalRating = 0;
    for (size_t i = 0; i < trips.size(); i += 1) {
        totalDays += trips[i].days;
        totalCost += trips[i].cost;
        totalRating += trips[i].rating;
    }
    long long average = 0;
    if (!trips.empty()) {
        average = totalRating / static_cast<long long>(trips.size());
    }
    Trip winner;
    string bestId = "-";
    if (bestTrip(trips, winner)) {
        bestId = winner.id;
    }
    string line = "STATS trips=" + to_string(trips.size()) + " days=" + to_string(totalDays) +
                  " cost=" + to_string(totalCost) + " avg=" + to_string(average) +
                  " median=" + to_string(medianRating(trips)) +
                  " years=" + to_string(distinctYears(trips)) + " best=" + bestId;
    return line;
}

static bool cheaper(const Trip &left, const Trip &right) {
    if (left.cost != right.cost) {
        return left.cost < right.cost;
    }
    return left.id < right.id;
}

vector<Trip> plannedTrips(vector<Trip> trips) {
    vector<Trip> planned;
    for (size_t i = 0; i < trips.size(); i += 1) {
        if (trips[i].year >= PLAN_EPOCH) {
            planned.push_back(trips[i]);
        }
    }
    for (size_t i = 1; i < planned.size(); i += 1) {
        Trip probe = planned[i];
        size_t j = i;
        while (j > 0 && cheaper(probe, planned[j - 1])) {
            planned[j] = planned[j - 1];
            j -= 1;
        }
        planned[j] = probe;
    }
    return planned;
}

vector<string> renderPlan(Store &store, const vector<string> &argv) {
    vector<string> lines;
    if (argv.size() != 1) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    long long budget = 0;
    if (!parseIntStrict(argv[0], budget)) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    if (budget < 0 || budget > 1000000000LL) {
        lines.push_back("ERR DOMAIN");
        return lines;
    }
    long long used = 0;
    vector<string> chosen;
    vector<Trip> planned = plannedTrips(store.ordered());
    for (size_t i = 0; i < planned.size(); i += 1) {
        if (used + planned[i].cost <= budget) {
            chosen.push_back(planned[i].id);
            used += planned[i].cost;
        }
    }
    string ids = "-";
    for (size_t i = 0; i < chosen.size(); i += 1) {
        if (i == 0) {
            ids = chosen[i];
        } else {
            ids += "," + chosen[i];
        }
    }
    lines.push_back("PLAN count=" + to_string(chosen.size()) + " cost=" + to_string(used) +
                    " ids=" + ids);
    return lines;
}
