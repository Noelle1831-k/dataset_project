#include "app.hpp"

using namespace std;

static const int PENALTY[3][3] = {{0, 1, 2}, {1, 2, 3}, {2, 4, 6}};
static const int SCORE_MAX[3] = {1, 3, 3};

bool doScore(Match &match, const string &teamName, const string &playerName,
             const string &pointsText, vector<string> &lines, Record &record) {
    int team = teamIndex(match, teamName);
    if (team < 0) {
        lines = {"ERR TEAM"};
        return false;
    }
    if (!validName(playerName)) {
        lines = {"ERR PLAYER"};
        return false;
    }
    int points = 0;
    if (!parseIntStrict(pointsText, 1, SCORE_MAX[match.sport], points)) {
        lines = {"ERR POINTS"};
        return false;
    }
    int idx = findPlayer(match, playerName);
    if (idx >= 0 && match.players[idx].ejected) {
        lines = {"ERR EJECTED"};
        return false;
    }
    if (idx >= 0 && match.players[idx].team != team) {
        lines = {"ERR PLAYER"};
        return false;
    }
    if (match.plays >= MAX_PLAYS) {
        lines = {"ERR CAPACITY"};
        return false;
    }
    if (idx < 0) {
        if (static_cast<int>(match.players.size()) >= MAX_PLAYERS) {
            lines = {"ERR CAPACITY"};
            return false;
        }
        idx = addPlayer(match, playerName, team);
    }
    Player &player = match.players[idx];
    player.pts += points;
    match.score[team] += points;
    match.playLog.push_back(points);
    match.plays++;
    lines.clear();
    lines.push_back("OK SCORE " + playerName + " team=" + match.teams[team] +
                    " pts=" + to_string(points) + " score=" + to_string(match.score[0]) +
                    "-" + to_string(match.score[1]));
    record.kind = "SCORE";
    record.player = playerName;
    record.team = team;
    record.points = points;
    record.ejected = false;
    record.yellowBefore = player.yellow;
    return true;
}

bool doFoul(Match &match, const string &teamName, const string &playerName,
            const string &severityText, vector<string> &lines, Record &record) {
    int team = teamIndex(match, teamName);
    if (team < 0) {
        lines = {"ERR TEAM"};
        return false;
    }
    if (!validName(playerName)) {
        lines = {"ERR PLAYER"};
        return false;
    }
    int severity = 0;
    if (!parseIntStrict(severityText, 1, 3, severity)) {
        lines = {"ERR SEVERITY"};
        return false;
    }
    int idx = findPlayer(match, playerName);
    if (idx >= 0 && match.players[idx].ejected) {
        lines = {"ERR EJECTED"};
        return false;
    }
    if (idx >= 0 && match.players[idx].team != team) {
        lines = {"ERR PLAYER"};
        return false;
    }
    if (match.fouls >= MAX_FOULS) {
        lines = {"ERR CAPACITY"};
        return false;
    }
    if (idx < 0) {
        if (static_cast<int>(match.players.size()) >= MAX_PLAYERS) {
            lines = {"ERR CAPACITY"};
            return false;
        }
        idx = addPlayer(match, playerName, team);
    }
    Player &player = match.players[idx];
    int yellowBefore = player.yellow;
    int penalty = PENALTY[match.sport][severity - 1];
    player.fouls++;
    int yellow = yellowBefore;
    bool ejected = false;
    if (sportName(match) == "SOCCER" && severity == 2) {
        yellow++;
        player.yellow = yellow;
        if (yellow >= 2) {
            ejected = true;
        }
    } else if (severity == 3) {
        ejected = true;
    }
    if (ejected) {
        player.ejected = true;
    }
    int opponent = 1 - team;
    match.score[opponent] += penalty;
    match.fouls++;
    lines.clear();
    lines.push_back("OK FOUL " + playerName + " team=" + match.teams[team] +
                    " sev=" + to_string(severity) + " pen=" + to_string(penalty) +
                    " score=" + to_string(match.score[0]) + "-" + to_string(match.score[1]));
    if (ejected) {
        lines.push_back("EJECT " + playerName);
    }
    record.kind = "FOUL";
    record.player = playerName;
    record.team = team;
    record.points = penalty;
    record.ejected = ejected;
    record.yellowBefore = yellowBefore;
    return true;
}
