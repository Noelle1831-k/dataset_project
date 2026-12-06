#include "app.hpp"

#include <algorithm>

using namespace std;

vector<string> stateLines(const Match &match, int undoDepth) {
    string line = "STATE sport=" + sportName(match) +
                  " home=" + match.teams[0] + " away=" + match.teams[1] +
                  " score=" + to_string(match.score[0]) + "-" + to_string(match.score[1]) +
                  " players=" + to_string(match.players.size()) +
                  " plays=" + to_string(match.plays) + " fouls=" + to_string(match.fouls) +
                  " ejected=" + to_string(countEjected(match)) +
                  " undo=" + to_string(undoDepth);
    return {line};
}

vector<string> teamLines(const Match &match, const string &name) {
    int team = teamIndex(match, name);
    if (team < 0) {
        return {"ERR TEAM"};
    }
    vector<Player> roster;
    for (const Player &player : match.players) {
        if (player.team == team) {
            roster.push_back(player);
        }
    }
    sort(roster.begin(), roster.end(), [](const Player &a, const Player &b) {
        return a.name < b.name;
    });
    vector<string> lines;
    lines.push_back("TEAM " + name + " score=" + to_string(match.score[team]) +
                    " players=" + to_string(roster.size()));
    for (const Player &player : roster) {
        int flag = player.ejected ? 1 : 0;
        lines.push_back("P " + player.name + " pts=" + to_string(player.pts) +
                        " fouls=" + to_string(player.fouls) +
                        " yellow=" + to_string(player.yellow) +
                        " ejected=" + to_string(flag));
    }
    lines.push_back("END");
    return lines;
}
