#include "app.hpp"

using namespace std;

Site *State::find_site(const string &site_id) {
    for (size_t i = 0; i < sites.size(); ++i) {
        if (sites[i].id == site_id) {
            return &sites[i];
        }
    }
    return nullptr;
}

Trip *State::find_trip(const string &trip_id) {
    for (size_t i = 0; i < trips.size(); ++i) {
        if (trips[i].id == trip_id) {
            return &trips[i];
        }
    }
    return nullptr;
}

void State::add_site(const Site &record) {
    sites.push_back(record);
}

void State::add_trip(const Trip &record) {
    trips.push_back(record);
}

void State::drop_site(const string &site_id) {
    for (size_t i = 0; i < sites.size(); ++i) {
        if (sites[i].id == site_id) {
            sites.erase(sites.begin() + (long)i);
            return;
        }
    }
}

void State::drop_trip(const string &trip_id) {
    for (size_t i = 0; i < trips.size(); ++i) {
        if (trips[i].id == trip_id) {
            trips.erase(trips.begin() + (long)i);
            return;
        }
    }
}

Visit *State::find_visit(Trip &trip, const string &site_id) {
    for (size_t i = 0; i < trip.visits.size(); ++i) {
        if (trip.visits[i].site == site_id) {
            return &trip.visits[i];
        }
    }
    return nullptr;
}

int State::visit_count(const Trip &trip) const {
    return (int)trip.visits.size();
}

int State::day_load(Trip &trip, int day) {
    int load = 0;
    for (size_t i = 0; i < trip.visits.size(); ++i) {
        if (trip.visits[i].day == day) {
            Site *site = find_site(trip.visits[i].site);
            if (site != nullptr) {
                load += site->duration;
            }
        }
    }
    return load;
}

int State::spent(Trip &trip) {
    int total = 0;
    for (size_t i = 0; i < trip.visits.size(); ++i) {
        Site *site = find_site(trip.visits[i].site);
        if (site != nullptr) {
            total += site->fee;
        }
    }
    return total;
}

void State::record(const HistoryEntry &entry) {
    history.push_back(entry);
    if ((int)history.size() > HISTORY_LIMIT) {
        history.erase(history.begin());
    }
}

bool State::pop_record(HistoryEntry &out) {
    if (history.empty()) {
        return false;
    }
    out = history.back();
    history.pop_back();
    return true;
}

vector<Site> State::site_list() const {
    return sites;
}
