#include "app.hpp"

#include <sstream>
#include <string>

using namespace std;

string pickTopTeam(const World &state) {
    if (state.teamKills[0] > state.teamKills[1]) {
        return "A";
    }
    if (state.teamKills[1] > state.teamKills[0]) {
        return "B";
    }
    if (state.teamDamage[0] > state.teamDamage[1]) {
        return "A";
    }
    if (state.teamDamage[1] > state.teamDamage[0]) {
        return "B";
    }
    return "NONE";
}

string arenaStats(World &state, const vector<string> &args) {
    expectArgs(args, 0);
    requireReady(state);
    int tanks = static_cast<int>(state.tanks.size());
    int avgHp = 0;
    if (tanks > 0) {
        avgHp = teamHpTotal(state) / tanks;
    }
    int totalKills = state.teamKills[0] + state.teamKills[1];
    int totalDamage = state.teamDamage[0] + state.teamDamage[1];
    int aliveA = teamAlive(state, "A");
    int aliveB = teamAlive(state, "B");
    ostringstream out;
    out << "STATS tanks=" << tanks << " destroyed=" << state.destroyed
        << " powerups=" << state.powers.size() << " total_kills=" << totalKills
        << " total_damage=" << totalDamage << " avg_hp=" << avgHp
        << " top_team=" << pickTopTeam(state)
        << " A=" << aliveA << "/" << state.teamKills[0] << "/"
        << state.teamDamage[0]
        << " B=" << aliveB << "/" << state.teamKills[1] << "/"
        << state.teamDamage[1];
    return out.str();
}
