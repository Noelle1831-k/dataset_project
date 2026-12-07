#ifndef FITNESSMENTOR_COMMON_HPP
#define FITNESSMENTOR_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

extern const std::vector<std::string> GOALS;
extern const std::vector<std::string> EQUIPMENT;
extern const std::vector<std::string> MUSCLES;
extern const std::vector<std::string> MUSCLE_ORDER;
extern const std::vector<std::string> METRICS;
extern const std::map<std::string, std::map<std::string, i64>> GOAL_WEIGHTS;

enum class Status { Ok, BadArg, NotFound, Empty };

struct EngineError : public std::exception {
    std::string errorCode;
    explicit EngineError(const std::string &code) : errorCode(code) {}
    const char *what() const noexcept override { return errorCode.c_str(); }
};

struct Profile {
    std::string user;
    std::string goal;
    int level = 0;
    std::string equipment;
    int minutes = 0;
    i64 sessions = 0;
    i64 points = 0;
    i64 totalMinutes = 0;
    i64 totalReps = 0;
    i64 totalEffort = 0;
    std::vector<i64> effortHist = std::vector<i64>(6, 0);
    std::map<std::string, i64> musclePoints;
};

struct Exercise {
    std::string ex;
    std::string name;
    std::string muscle;
    std::string equipment;
    int level = 0;
    int minutes = 0;
    int intensity = 0;
};

struct ParsedLine {
    std::string command;
    std::unordered_map<std::string, std::string> args;
};

struct Registry {
    std::unordered_map<std::string, Profile> profiles;
    std::unordered_map<std::string, Exercise> exercises;
    std::vector<std::string> exerciseOrder;
    Profile *getProfile(const std::string &user);
    const Profile *getProfile(const std::string &user) const;
    void upsertProfile(const Profile &profile);
    bool removeProfile(const std::string &user);
    Exercise *getExercise(const std::string &ex);
    const Exercise *getExercise(const std::string &ex) const;
    void addExercise(const Exercise &exercise);
    void truncateExercises(std::size_t count);
    std::size_t profileCount() const;
    std::size_t exerciseCount() const;
    std::vector<Profile> orderedProfiles() const;
    std::vector<Exercise> exerciseValues() const;
};

struct JournalEntry {
    enum class Kind { ProfileSnapshot, LibrarySnapshot };
    Kind kind = Kind::ProfileSnapshot;
    std::string user;
    bool hadOld = false;
    Profile oldProfile;
    std::size_t libraryCount = 0;
};

struct Journal {
    std::vector<JournalEntry> entries;
    void recordProfile(const Profile *profile, const std::string &user);
    void recordLibrary(std::size_t count);
    std::size_t depth() const;
    std::size_t rollback(Registry &registry, std::size_t steps);
};

struct PlanItem {
    int slot = 0;
    Exercise exercise;
    i64 score = 0;
};

struct PlanResult {
    std::vector<PlanItem> items;
    i64 totalMinutes = 0;
    i64 totalScore = 0;
};

struct RankRow {
    int position = 0;
    Profile profile;
    i64 value = 0;
};

std::string trim(const std::string &text);
std::string upperCase(std::string text);
bool isTokenChar(char ch);
ParsedLine parseLine(const std::string &line);
void requireKeys(const std::unordered_map<std::string, std::string> &args,
                 const std::vector<std::string> &required);
i64 decodeInt(const std::unordered_map<std::string, std::string> &args,
              const std::string &key, i64 low, i64 high);
std::string decodeChoice(const std::unordered_map<std::string, std::string> &args,
                         const std::string &key, const std::vector<std::string> &choices);
std::string decodeId(const std::unordered_map<std::string, std::string> &args,
                     const std::string &key, std::size_t maximum = 32);

Profile cloneProfile(const Profile &profile);
Profile buildProfile(const std::unordered_map<std::string, std::string> &args);
Exercise buildExercise(const std::unordered_map<std::string, std::string> &args);
bool isCompatible(const Profile &profile, const Exercise &exercise);
void carryTotals(Profile &target, const Profile *source);

i64 exerciseScore(const Profile &profile, const Exercise &exercise);
PlanResult buildPlan(const Registry &registry, const Profile &profile);
i64 metricValue(const Profile &profile, const std::string &metric);
std::vector<RankRow> leaderboard(const Registry &registry, const std::string &metric,
                                std::size_t limit);

std::vector<std::string> registerProfile(Registry &registry, Journal &journal,
                                        const std::unordered_map<std::string, std::string> &args);
std::vector<std::string> addExerciseCommand(Registry &registry, Journal &journal,
                                           const std::unordered_map<std::string, std::string> &args);
std::vector<std::string> generatePlan(Registry &registry,
                                     const std::unordered_map<std::string, std::string> &args);
std::vector<std::string> logSession(Registry &registry, Journal &journal,
                                   const std::unordered_map<std::string, std::string> &args);

i64 medianEffort(const Profile &profile);
std::string leadingMuscle(const Profile &profile);
std::vector<std::string> reportLines(const Profile &profile);
std::vector<std::string> leaderboardLines(const std::string &metric,
                                         const std::vector<RankRow> &rows);

}  // namespace engine

#endif
