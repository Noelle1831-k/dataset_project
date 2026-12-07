#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> engine::kModes = {"LENIENT", "STANDARD", "STRICT"};
const vector<string> engine::kFlagKinds = {"FOUL", "OFFSIDE", "CARD", "TIME", "GOAL"};

namespace {

const map<string, i64> kModeWeights = {
    {"LENIENT", 1}, {"STANDARD", 2}, {"STRICT", 3},
};

const map<string, i64> kPenalties = {
    {"FOUL", 60}, {"OFFSIDE", 40}, {"CARD", 225}, {"TIME", 30}, {"GOAL", 0},
};

bool known_mode(const string &mode) {
    return kModeWeights.find(mode) != kModeWeights.end();
}

}  // namespace

void engine::dom_clamp(Team &team) {
    if (team.discipline < kDiscMin) {
        team.discipline = kDiscMin;
    }
    if (team.discipline > kDiscMax) {
        team.discipline = kDiscMax;
    }
}

i64 engine::dom_mode_weight(const string &mode) {
    map<string, i64>::const_iterator it = kModeWeights.find(mode);
    if (it == kModeWeights.end()) {
        return 0;
    }
    return it->second;
}

bool engine::dom_penalty(const string &kind, const string &mode, i64 &out) {
    map<string, i64>::const_iterator it = kPenalties.find(kind);
    if (it == kPenalties.end()) {
        return false;
    }
    out = it->second * dom_mode_weight(mode);
    return true;
}

bool engine::dom_build(const string &home, const string &away,
                       const string &mode, Match &out) {
    if (home == away || !known_mode(mode)) {
        return false;
    }
    out = Match();
    out.home = home;
    out.away = away;
    out.mode = mode;
    Team homeTeam;
    homeTeam.ident = home;
    Team awayTeam;
    awayTeam.ident = away;
    out.teams[home] = homeTeam;
    out.teams[away] = awayTeam;
    return true;
}

vector<string> Match::ids() const {
    vector<string> out;
    out.push_back(home);
    out.push_back(away);
    return out;
}

Snapshot Match::snapshot() const {
    Snapshot snap;
    snap.tick = tick;
    snap.alerts = alerts;
    snap.flags = flags;
    snap.fouls = fouls;
    snap.cards = cards;
    snap.goals = goals;
    for (map<string, Team>::const_iterator it = teams.begin(); it != teams.end(); ++it) {
        const Team &team = it->second;
        vector<i64> values;
        values.push_back(team.goals);
        values.push_back(team.discipline);
        values.push_back(team.cards);
        values.push_back(team.fouls);
        values.push_back(team.offsides);
        values.push_back(team.times);
        snap.teams[it->first] = values;
    }
    return snap;
}

void Match::restore(const Snapshot &snap) {
    tick = snap.tick;
    alerts = snap.alerts;
    flags = snap.flags;
    fouls = snap.fouls;
    cards = snap.cards;
    goals = snap.goals;
    for (map<string, vector<i64> >::const_iterator it = snap.teams.begin();
         it != snap.teams.end(); ++it) {
        map<string, Team>::iterator found = teams.find(it->first);
        if (found == teams.end() || it->second.size() < 6) {
            continue;
        }
        Team &team = found->second;
        team.goals = it->second[0];
        team.discipline = it->second[1];
        team.cards = it->second[2];
        team.fouls = it->second[3];
        team.offsides = it->second[4];
        team.times = it->second[5];
    }
}

string engine::jr_int(i64 value) {
    return std::to_string(value);
}
