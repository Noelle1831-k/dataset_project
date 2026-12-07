#pragma once
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

constexpr int MAX_EXERCISES = 64;
constexpr int MAX_CLIENTS = 64;
constexpr int MAX_SESSIONS = 64;
constexpr int HISTORY_DEPTH = 16;
constexpr int MAX_TOKENS = 12;

enum class Err {
    Syntax, BadKey, DupKey, Missing, TooMany, BadArg, Range,
    Dup, NotFound, NotEligible, NoExercises, NoHistory, UnknownCmd
};

const char *code_text(Err code);

struct CliError {
    Err code;
    explicit CliError(Err value) : code(value) {}
};

struct Token {
    std::string key;
    std::string value;
};

struct Line {
    std::string command;
    std::vector<Token> tokens;
};

Line lex_line(const std::string &text);
const std::string *lookup(const Line &line, const std::string &key);
void require_keys(const Line &line, const std::vector<std::string> &needed,
                  const std::vector<std::string> &optional = {});
i64 parse_int(const Line &line, const std::string &key, i64 low, i64 high);
std::string parse_id(const Line &line, const std::string &key);

enum class Muscle { Chest, Back, Legs, Core, Arms, Cardio };
enum class Goal { Strength, FatLoss, Endurance, Mobility };
enum class Equip { None, Db, Bar, Mach, Cardio, Any };

const char *muscle_name(Muscle muscle);
const char *goal_name(Goal goal);
const char *equip_name(Equip equip);
bool muscle_from(const std::string &text, Muscle &out);
bool goal_from(const std::string &text, Goal &out);
bool equip_from(const std::string &text, Equip &out);
const std::vector<Muscle> &focus_cycle(Goal goal);
void prescription(Goal goal, int &sets, int &reps);

struct Exercise {
    std::string id;
    std::string name;
    Muscle muscle = Muscle::Chest;
    int level = 1;
    Equip equip = Equip::None;
    int dur = 5;
};

struct Client {
    std::string id;
    Goal goal = Goal::Strength;
    int level = 1;
    Equip equip = Equip::Any;
    int minutes = 15;
    std::vector<i64> sessions;
    int count = 0;
    i64 total = 0;
    i64 best = 0;
    std::array<i64, 6> muscles{};
    bool has_plan = false;
    int plan_weeks = 0;
    int plan_days = 0;
    i64 plan_total = 0;
};

Exercise build_exercise(const Line &line);
Client build_client(const Line &line);
bool compatible(const Client &client, const Exercise &exercise);

struct Registry {
    std::map<std::string, Exercise> exercises;
    std::map<std::string, Client> clients;
    std::vector<const Exercise *> usable(const Client &client) const;
    int exercise_count() const;
    int client_count() const;
    i64 total_volume() const;
};

struct Snapshot {
    Registry state;
    std::string label;
    int step = 0;
};

struct Journal {
    std::deque<Snapshot> entries;
    void push(const Registry &state, const std::string &label, int step);
    bool empty() const;
    bool pop(Snapshot &out);
    void trim();
    int depth() const;
};

struct Engine {
    Registry registry;
    Journal journal;
    int step = 0;
    void record(const std::string &label);
    std::vector<std::string> cmd_register(const Line &line);
    std::vector<std::string> cmd_addex(const Line &line);
    std::vector<std::string> cmd_removeex(const Line &line);
    std::vector<std::string> cmd_plan(const Line &line);
    std::vector<std::string> cmd_log(const Line &line);
    std::vector<std::string> cmd_rollback(const Line &line);
};

std::vector<std::string> render_search(const Registry &registry, const Line &line);
std::vector<std::string> render_board(const Registry &registry, const Line &line);

i64 mean_value(i64 total, int sessions);
i64 median_value(std::vector<i64> values);
i64 percentile90(std::vector<i64> values);
std::string muscle_text(const Client &client);
std::string render_report(const Client &client);
}
