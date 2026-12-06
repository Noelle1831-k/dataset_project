#pragma once
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Exercise {
    std::string id;
    std::string name;
    std::string category;
    std::string equipment;
    int minutes = 0;
    int intensity = 0;
    int calories = 0;
    int popularity = 0;
};

struct User {
    std::string id;
    std::string goal;
    std::string equipment;
    int level = 0;
    int maxMinutes = 0;
    int sessions = 0;
    int totalMinutes = 0;
    int totalCalories = 0;
};

struct PlanItem {
    std::string id;
    int minutes = 0;
    int intensity = 0;
};

struct Plan {
    std::string id;
    std::string userId;
    std::vector<PlanItem> items;
    int minutes = 0;
    int calories = 0;
    bool completed = false;
};

struct Action {
    std::string kind;
    std::string id;
    std::string planId;
    int minutes = 0;
    int intensity = 0;
    int calories = 0;
    Exercise oldExercise;
    User oldUser;
    bool oldUserValid = false;
    std::vector<std::string> itemIds;
};

struct App {
    std::map<std::string, Exercise> exercises;
    std::map<std::string, User> users;
    std::map<std::string, Plan> plans;
    std::vector<Action> history;
};

struct Counts {
    int exercises = 0;
    int users = 0;
    int plans = 0;
    int completed = 0;
    int minutes = 0;
    int calories = 0;
};

struct CommandResult {
    std::string error;
    std::vector<std::string> lines;
};

App makeApp();
bool splitLine(const std::string &line, std::vector<std::string> &tokens);
bool parseInteger(const std::string &text, int &value);
bool validId(const std::string &text);
bool parseExercise(const std::vector<std::string> &tokens, int start, Exercise &out, std::string &error);
bool parseProfile(const std::vector<std::string> &tokens, int start, User &out, std::string &error);
int equipmentTier(const std::string &name);
int goalBonus(const std::string &goal, const std::string &category);
Exercise *findExercise(App &app, const std::string &id);
User *findUser(App &app, const std::string &id);
Plan *findPlan(App &app, const std::string &id);
Counts globalCounts(const App &app);
int candidateScore(const Exercise &item, const User &user);
std::vector<PlanItem> buildRoute(const App &app, const User &user);
std::vector<Exercise> topExercises(const App &app, int count, bool hasCategory, const std::string &category);
std::string addExercise(App &app, const Exercise &values);
std::string updateExercise(App &app, const std::string &id, int minutes, int intensity, int calories);
std::string deleteExercise(App &app, const std::string &id);
std::string setProfile(App &app, const User &values);
std::string generatePlan(App &app, const std::string &uid, const std::string &planId, Plan &out);
std::string logPlan(App &app, const std::string &uid, const std::string &planId, int actual, int &earned);
bool canRecord(const App &app);
void record(App &app, const Action &action);
std::string undo(App &app, std::string &kind, std::string &id);
std::vector<std::string> exerciseLines(const App &app, bool hasCategory, const std::string &category);
std::string profileLine(const User &user);
std::vector<std::string> planLines(const Plan &plan);
std::string globalStats(const App &app);
bool userStats(const App &app, const std::string &uid, std::string &line);
std::vector<std::string> topLines(const std::vector<Exercise> &items);
