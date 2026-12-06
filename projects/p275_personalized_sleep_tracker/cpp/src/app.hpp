#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <map>
#include <string>
#include <vector>

const int MAX_LOGS = 256;
const int MAX_HIST = 64;
const int MIN_DURATION = 60;
const int MAX_DURATION = 900;
const int CHRONO_IDEAL[3] = {1290, 1350, 1410};

const int KIND_CREATE = 1;
const int KIND_DELETE = 2;
const int KIND_UPDATE = 3;

const int FIELD_BED = 1;
const int FIELD_WAKE = 2;
const int FIELD_QUALITY = 3;
const int FIELD_CAFFEINE = 4;
const int FIELD_EXERCISE = 5;
const int FIELD_DATE = 6;

const int SORT_DATE = 0;
const int SORT_DUR = 1;
const int SORT_QUALITY = 2;
const int SORT_SCORE = 3;

struct Log {
    int lid = 0;
    std::string date;
    int bed = 0;
    int wake = 0;
    int quality = 0;
    int caffeine = 0;
    int exercise = 0;

    int duration() const;
};

struct Action {
    int kind = 0;
    int lid = 0;
    int field = 0;
    bool hasSnap = false;
    Log snap;
};

struct User {
    std::string uid;
    std::string name;
    int target = 0;
    int chrono = 1;
    std::vector<Log> logs;
    std::vector<Action> hist;

    int indexOf(int lid) const;
    Log *findLog(int lid);
};

struct World {
    std::map<std::string, User> users;

    User *findUser(const std::string &uid);
    User *registerUser(const std::string &uid, const std::string &name,
                       int target, int chrono);
};

struct AverageSet {
    int avgDur = 0;
    int avgQ = 0;
    int avgScore = 0;
    int avgBed = 0;
    int count = 0;
};

struct Issue {
    std::string code;
    int value = 0;
};

// parser.cpp
std::vector<std::string> tokenize(const std::string &line);
bool parseInt(const std::string &text, int &out);
bool parseUid(const std::string &text, std::string &out);
bool parseName(const std::string &text, std::string &out);
bool parseDate(const std::string &text, std::string &out);
bool parseChrono(const std::string &text, int &out);
bool parseField(const std::string &text, int &out);
bool parseSort(const std::string &text, int &out);
bool parseOrder(const std::string &text, int &out);
int clampValue(int value, int low, int high);

// store.cpp
int normDuration(int bed, int wake);
int chronoIdeal(int chrono);
Log copyLog(const Log &log);
int readField(const Log &log, int field);
void writeField(Log &log, int field, int value);
int dateOrdinal(const std::string &date);
int maxStreak(const User &user);

// history.cpp
void recordAction(User &user, const Action &action);
bool revertAction(User &user, const Action &action);
void handleUndo(World &world, const std::vector<std::string> &toks);

// mutations.cpp
void handleUser(World &world, const std::vector<std::string> &toks);
void handleLog(World &world, const std::vector<std::string> &toks);
void handleUpd(World &world, const std::vector<std::string> &toks);
void handleDel(World &world, const std::vector<std::string> &toks);

// ranking.cpp
int bedDistance(int bed, int ideal);
int logScore(const User &user, const Log &log);
int userAverage(const User &user);
std::vector<const User *> rankedUsers(const World &world);
void handleRank(World &world, const std::vector<std::string> &toks);

// query.cpp
int compareKeys(const User &user, const Log &left, const Log &right, int key);
std::vector<const Log *> orderedLogs(const User &user, int key, bool descending);
void handleList(World &world, const std::vector<std::string> &toks);

// analytics.cpp
int isqrt(int value);
AverageSet averages(const User &user);
int bedSpread(const User &user, int meanBed);
const Log *bestLog(const User &user, int &bestScore);
std::vector<Issue> recommendations(const User &user);
void handleStats(World &world, const std::vector<std::string> &toks);
void handleRec(World &world, const std::vector<std::string> &toks);

#endif
