#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<Athlete> filter_sport(const vector<Athlete> &players, const string &sport) {
    vector<Athlete> selected;
    for (const Athlete &athlete : players) {
        if (athlete.sport == sport) selected.push_back(athlete);
    }
    return selected;
}

vector<Athlete> rank_top(const vector<Athlete> &players, size_t limit) {
    vector<Athlete> ordered = players;
    sort(ordered.begin(), ordered.end(), [](const Athlete &left, const Athlete &right) {
        if (left.rating != right.rating) return left.rating > right.rating;
        if (left.sessions != right.sessions) return left.sessions > right.sessions;
        return left.ident < right.ident;
    });
    if (limit == 0) return {};
    if (ordered.size() > limit) ordered.resize(limit);
    return ordered;
}

vector<string> top_ids(const vector<Athlete> &players, size_t limit) {
    vector<string> ids;
    for (const Athlete &athlete : rank_top(players, limit)) ids.push_back(athlete.ident);
    return ids;
}

}  // namespace engine
