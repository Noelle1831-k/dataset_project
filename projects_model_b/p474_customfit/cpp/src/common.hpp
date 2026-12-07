#pragma once

#include <algorithm>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::map<std::string, std::string>;

extern const std::vector<std::string> GOALS;
extern const std::vector<std::string> EQUIPMENTS;
extern const std::vector<std::string> SORT_KEYS;

struct Exercise {
    std::string code;
    std::string name;
    std::string focus;
    int min_level;
    int equipment;
    i64 load;
};

struct Session {
    int day = 0;
    int minutes = 0;
    i64 load = 0;
    std::string routine;
};

struct Plan {
    bool exists = false;
    std::string plan_id;
    int revision = 0;
    std::vector<Session> sessions;
    int rest_days = 0;
    int weekly_minutes = 0;
    i64 total_load = 0;
};

struct User {
    std::string user_id;
    int level = 1;
    std::string goal;
    int days = 2;
    int minutes = 20;
    std::string equipment;
    int adherence = 0;
    int revision = 1;
    Plan plan;
};

struct Snapshot {
    std::map<std::string, User> users;
    int next_plan = 1;
};

struct Registry {
    std::map<std::string, User> users;
    int next_plan = 1;

    User *get(const std::string &user_id);
    const User *get(const std::string &user_id) const;
    bool has(const std::string &user_id) const;
    void add(const User &user);
    bool remove(const std::string &user_id);
    std::size_t count() const;
    std::vector<User *> values();
    std::vector<const User *> values() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
};

struct Journal {
    static const std::size_t CAPACITY = 64;
    std::deque<Snapshot> entries;

    void record(const Registry &registry, const std::string &label);
    int depth() const;
    int rollback(Registry &registry, int steps);
};

struct ParsedLine {
    enum class Kind { Blank, Command, Error };
    Kind kind = Kind::Blank;
    std::string command;
    Args args;
    std::string code;
};

ParsedLine parse_line(const std::string &text);
bool parse_int(const std::string &raw, i64 low, i64 high, i64 &value);
bool parse_choice(const std::string &raw, const std::vector<std::string> &choices,
                  std::string &value);
bool valid_id(const std::string &raw, std::size_t limit = 16);
std::string trim_text(const std::string &text);

const std::vector<Exercise> &catalog();
const Exercise *find_exercise(const std::string &code);
int equipment_rank(const std::string &equipment);
int seed_of(const std::string &user_id);
std::vector<Exercise> eligible_exercises(const std::string &goal, int level,
                                         const std::string &equipment);
User create_user(const std::string &user_id, int level, const std::string &goal,
                 int days, int minutes, const std::string &equipment, int adherence);

std::vector<std::string> filter_users(const Registry &registry, const Args &args);
std::vector<std::string> leaderboard(const Registry &registry, const Args &args);
std::vector<std::string> report_user(const Registry &registry, const Args &args);

class OperationEngine {
public:
    std::vector<std::string> execute(const std::string &command, const Args &args);
    Registry &registry() { return repo_; }

private:
    Registry repo_;
    Journal journal_;
    std::vector<std::string> reg_register(const Args &args);
    std::vector<std::string> reg_update(const Args &args);
    std::vector<std::string> reg_remove(const Args &args);
    std::vector<std::string> reg_generate(const Args &args);
    std::vector<std::string> reg_rollback(const Args &args);
};
} // namespace engine
