#include "common.hpp"

using namespace std;

namespace engine {

int side_index(const string& side) {
    if (side == "home") {
        return 0;
    }
    if (side == "away") {
        return 1;
    }
    return -1;
}

int type_index(const string& kind) {
    if (kind == "shot") {
        return 0;
    }
    if (kind == "pass") {
        return 1;
    }
    if (kind == "press") {
        return 2;
    }
    if (kind == "foul") {
        return 3;
    }
    return -1;
}

const char* side_name(int side) {
    return side == 1 ? "away" : "home";
}

bool valid_venue(const string& venue) {
    return venue == "HOME" || venue == "AWAY" || venue == "NEUTRAL";
}

bool valid_weather(const string& weather) {
    return weather == "CLEAR" || weather == "RAIN" || weather == "WIND";
}

Match make_match(const string& mid, const string& home, const string& away,
                 const string& venue, const string& weather, i64 seed) {
    Match match;
    match.mid = mid;
    match.home = home;
    match.away = away;
    match.venue = venue;
    match.weather = weather;
    match.seed = seed;
    return match;
}

MatchSnapshot make_snapshot(const Match& match) {
    MatchSnapshot snapshot;
    snapshot.tick = match.tick;
    snapshot.score[0] = match.score[0];
    snapshot.score[1] = match.score[1];
    snapshot.stats[0] = match.stats[0];
    snapshot.stats[1] = match.stats[1];
    snapshot.events = match.events.size();
    return snapshot;
}

void restore_match(Match& match, const MatchSnapshot& snapshot) {
    match.tick = snapshot.tick;
    match.score[0] = snapshot.score[0];
    match.score[1] = snapshot.score[1];
    match.stats[0] = snapshot.stats[0];
    match.stats[1] = snapshot.stats[1];
    match.events.resize(snapshot.events);
    match.undos += 1;
}

string other_side(const string& side) {
    return side == "home" ? "away" : "home";
}

}  // namespace engine
