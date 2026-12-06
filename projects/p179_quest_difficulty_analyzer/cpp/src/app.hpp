#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#define ERR_UNKNOWN "UNKNOWN_CMD"
#define ERR_ARGS "ARG_COUNT"
#define ERR_ID "BAD_ID"
#define ERR_NUM "BAD_NUM"
#define ERR_RANGE "BAD_RANGE"
#define ERR_DUP "DUP_ID"
#define ERR_MISS "NOT_FOUND"
#define ERR_HISTORY "EMPTY_HISTORY"
#define ERR_GRADE "BAD_GRADE"
#define ERR_K "BAD_K"
#define ERR_FULL "FULL"

const int MAX_QUESTS = 256;
const int MAX_HISTORY = 256;

struct Quest {
    std::string qid;
    int enemy;
    int skill;
    int time;
};

struct Roster {
    std::map<std::string, Quest> items;
};

struct HistoryEntry {
    std::string action;
    Quest quest;
};

struct UndoStack {
    std::vector<HistoryEntry> entries;
};

std::vector<std::string> splitLine(const std::string &line);
bool validId(const std::string &text);
bool parseInteger(const std::string &token, int &value);
bool parseParams(const std::vector<std::string> &tokens, std::size_t start,
                 int &enemy, int &skill, int &time);
bool inParamRange(int enemy, int skill, int time);
bool validGrade(const std::string &token);
bool positiveK(const std::string &token, int &value);

int questScore(const Quest &quest);
std::string questGrade(int score);
bool validValues(int enemy, int skill, int time);
const Quest *rosterFind(const Roster &roster, const std::string &qid);
void rosterInsert(Roster &roster, const Quest &quest);
bool rosterErase(Roster &roster, const std::string &qid);
std::vector<Quest> rosterSnapshot(const Roster &roster);

void historyRecord(UndoStack &undo, const std::string &action, const Quest &quest);
bool historyRevert(UndoStack &undo, Roster &roster, std::string &action, std::string &qid);

std::string addQuest(Roster &roster, UndoStack &undo, const std::string &qid,
                     int enemy, int skill, int time, Quest &created);
std::string updateQuest(Roster &roster, UndoStack &undo, const std::string &qid,
                        int enemy, int skill, int time, Quest &changed);
std::string deleteQuest(Roster &roster, UndoStack &undo, const std::string &qid);

std::string rateQuest(const Roster &roster, const std::string &qid);
bool gradeMatches(const Quest &quest, const std::string &grade);
std::vector<Quest> filteredQuests(const Roster &roster, const std::string &grade);

bool rankLess(const Quest &left, const Quest &right);
std::vector<Quest> rankedQuests(const Roster &roster, int width, const std::string &grade);
std::vector<std::string> topLines(const Roster &roster, int width, const std::string &grade);

std::string statsLine(const Roster &roster);

std::vector<std::string> runCommand(const std::vector<std::string> &tokens,
                                    Roster &roster, UndoStack &undo);
