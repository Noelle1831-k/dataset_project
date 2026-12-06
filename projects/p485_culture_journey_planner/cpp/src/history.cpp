#include "app.hpp"

using namespace std;

string cmd_undo(State &state) {
    HistoryEntry entry;
    if (!state.pop_record(entry)) {
        return "ERR NO_UNDO";
    }
    const string &action = entry.action;
    if (action == "ADD_SITE") {
        state.drop_site(entry.site);
    } else if (action == "ADD_TRIP") {
        state.drop_trip(entry.trip);
    } else if (action == "PLAN") {
        Trip *trip = state.find_trip(entry.trip);
        if (trip == nullptr) {
            return "ERR NO_UNDO";
        }
        Visit *visit = state.find_visit(*trip, entry.site);
        if (visit != nullptr) {
            for (size_t i = 0; i < trip->visits.size(); ++i) {
                if (trip->visits[i].site == entry.site) {
                    trip->visits.erase(trip->visits.begin() + (long)i);
                    break;
                }
            }
        }
    } else if (action == "UNPLAN") {
        Trip *trip = state.find_trip(entry.trip);
        if (trip == nullptr) {
            return "ERR NO_UNDO";
        }
        Visit visit;
        visit.site = entry.site;
        visit.day = entry.day;
        trip->visits.push_back(visit);
    } else if (action == "RATE") {
        Site *site = state.find_site(entry.site);
        if (site == nullptr) {
            return "ERR NO_UNDO";
        }
        site->rating = entry.old_rating;
    } else {
        return "ERR NO_UNDO";
    }
    return "OK " + action;
}
