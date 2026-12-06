#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Exercise {
    std::string eid;
    std::string name;
    std::string muscle;
    std::string equip;
    int duration = 0;
    int intensity = 0;
    int cal = 0;
};

struct Session {
    std::string exId;
    std::string muscle;
    int minutes = 0;
    int calories = 0;
};

struct User {
    std::string uid;
    std::string goal;
    int level = 1;
    int equipMask = 0;
    int maxDuration = 60;
    int totalMin = 0;
    int totalCal = 0;
    std::vector<Session> sessions;
};

struct UndoRec {
    int kind = 0;
    std::string key;
    Exercise ex;
    bool hasPrev = false;
    std::string prevGoal;
    int prevLevel = 0;
    int prevMask = 0;
    int prevDuration = 0;
};

struct AppState {
    std::vector<Exercise> exercises;
    std::vector<User> users;
    std::vector<UndoRec> undo;
    int seq = 0;
};

inline const std::vector<std::string> MUSCLES = {"chest", "back", "legs", "arms", "core", "cardio"};
inline const std::vector<std::string> EQUIPS = {"none", "dumbbell", "barbell", "machine", "band"};
inline const std::vector<std::string> GOALS = {"strength", "endurance", "weightloss"};

std::vector<std::string> tokenize(const std::string &line);
bool isWord(const std::string &text);
bool parseInteger(const std::string &text, int low, int high, int &out);
int equipIndex(const std::string &name);
bool parseEquipList(const std::string &text, int &mask);
int muscleRank(const std::string &name);

Exercise *findEx(AppState &state, const std::string &eid);
User *findUser(AppState &state, const std::string &uid);
bool hasEquip(const User &user, const std::string &equip);
void removeEx(AppState &state, const std::string &eid);

std::vector<std::string> cmdEx(AppState &state, const std::vector<std::string> &args);
std::vector<std::string> cmdUsr(AppState &state, const std::vector<std::string> &args);
std::vector<std::string> cmdLog(AppState &state, const std::vector<std::string> &args);
std::vector<std::string> cmdDel(AppState &state, const std::vector<std::string> &args);

std::vector<std::string> cmdUndo(AppState &state, const std::vector<std::string> &args);

std::vector<std::string> cmdFind(AppState &state, const std::vector<std::string> &args);

std::vector<Exercise *> eligiblePool(AppState &state, User &user);
std::vector<std::string> cmdPlan(AppState &state, const std::vector<std::string> &args);

std::vector<std::string> cmdStat(AppState &state, const std::vector<std::string> &args);

#endif
