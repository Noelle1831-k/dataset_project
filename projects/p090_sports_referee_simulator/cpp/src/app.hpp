#ifndef APP_HPP
#define APP_HPP

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_PLAYERS = 32;
const int MAX_PLAYS = 256;
const int MAX_FOULS = 256;
const int MAX_HISTORY = 512;
const int MAX_NAME = 16;

struct Player {
    std::string name;
    int team;
    int pts;
    int fouls;
    int yellow;
    bool ejected;
};

struct Match {
    bool init;
    int sport;
    std::string teams[2];
    int score[2];
    std::vector<Player> players;
    std::vector<int> playLog;
    int plays;
    int fouls;
};

struct Record {
    std::string kind;
    std::string player;
    int team;
    int points;
    bool ejected;
    int yellowBefore;
};

std::vector<std::string> splitTokens(const std::string &line);
std::string upperWord(const std::string &text);
bool isDigits(const std::string &text);
bool parseIntStrict(const std::string &text, int lo, int hi, int &out);
bool validName(const std::string &text);

int sportIndex(const std::string &name);
std::string sportName(const Match &match);
Match newMatch();
int teamIndex(const Match &match, const std::string &name);
int findPlayer(const Match &match, const std::string &name);
int addPlayer(Match &match, const std::string &name, int team);
int countEjected(const Match &match);
int playPoints(const Match &match);

bool doScore(Match &match, const std::string &teamName, const std::string &playerName,
             const std::string &pointsText, std::vector<std::string> &lines, Record &record);
bool doFoul(Match &match, const std::string &teamName, const std::string &playerName,
            const std::string &severityText, std::vector<std::string> &lines, Record &record);

int historyDepth(const std::vector<Record> &stack);
bool historyPush(std::vector<Record> &stack, const Record &record);
std::vector<std::string> historyUndo(Match &match, std::vector<Record> &stack);

std::vector<std::string> stateLines(const Match &match, int undoDepth);
std::vector<std::string> teamLines(const Match &match, const std::string &name);

std::vector<std::string> rankLines(const Match &match, const std::string &text);

std::vector<std::string> statsLines(const Match &match);

std::vector<std::string> initCommand(const std::vector<std::string> &tokens, Match &match);
std::vector<std::string> dispatch(const std::vector<std::string> &tokens, Match &match,
                                  std::vector<Record> &stack);

#endif
