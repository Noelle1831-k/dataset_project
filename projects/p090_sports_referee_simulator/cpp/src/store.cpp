#include "app.hpp"

using namespace std;

static const string SPORTS[3] = {"SOCCER", "BASKET", "HOCKEY"};

int sportIndex(const string &name) {
    for (int i = 0; i < 3; i++) {
        if (SPORTS[i] == name) {
            return i;
        }
    }
    return -1;
}

string sportName(const Match &match) {
    if (match.sport < 0 || match.sport >= 3) {
        return "";
    }
    return SPORTS[match.sport];
}

Match newMatch() {
    Match match;
    match.init = false;
    match.sport = -1;
    match.teams[0] = "";
    match.teams[1] = "";
    match.score[0] = 0;
    match.score[1] = 0;
    match.plays = 0;
    match.fouls = 0;
    return match;
}

int teamIndex(const Match &match, const string &name) {
    for (int i = 0; i < 2; i++) {
        if (match.teams[i] == name) {
            return i;
        }
    }
    return -1;
}

int findPlayer(const Match &match, const string &name) {
    for (int i = 0; i < static_cast<int>(match.players.size()); i++) {
        if (match.players[i].name == name) {
            return i;
        }
    }
    return -1;
}

int addPlayer(Match &match, const string &name, int team) {
    if (static_cast<int>(match.players.size()) >= MAX_PLAYERS) {
        return -1;
    }
    Player player;
    player.name = name;
    player.team = team;
    player.pts = 0;
    player.fouls = 0;
    player.yellow = 0;
    player.ejected = false;
    match.players.push_back(player);
    return static_cast<int>(match.players.size()) - 1;
}

int countEjected(const Match &match) {
    int total = 0;
    for (const Player &player : match.players) {
        if (player.ejected) {
            total++;
        }
    }
    return total;
}

int playPoints(const Match &match) {
    int total = 0;
    for (int value : match.playLog) {
        total += value;
    }
    return total;
}
