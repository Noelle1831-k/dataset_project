#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int SKILL_COUNT = 4;
const int MAX_IDENT = 16;
const int MAX_UNDO = 256;

enum UndoKind {
    UNDO_NONE = 0,
    UNDO_USER = 1,
    UNDO_EXERCISE = 2,
    UNDO_LOG = 3,
    UNDO_GOAL = 4
};

struct SkillSlot {
    int attempts;
    int points;
    long long score_sum;
};

struct User {
    std::string uid;
    int level;
    int attempts;
    long long points;
    long long score_sum;
    int best;
    int goal;
    SkillSlot skills[SKILL_COUNT];
};

struct Exercise {
    std::string eid;
    int skill;
    int difficulty;
    int base;
};

struct LogRecord {
    std::string uid;
    std::string eid;
    int skill;
    int score;
    long long awarded;
};

struct UndoEntry {
    int kind;
    std::string uid;
    int prev;
};

struct State {
    std::vector<User> users;
    std::vector<Exercise> exercises;
    std::vector<LogRecord> logs;
};

struct Candidate {
    const User *user;
    const SkillSlot *slot;
};

extern const char *const SKILL_NAMES[SKILL_COUNT];

std::vector<std::string> tokenize(const std::string &line);
bool is_ident(const std::string &tok);
bool parse_int(const std::string &tok, long long &out);
bool in_range(long long value, long long low, long long high);
int skill_index(const std::string &tok);
std::string skill_name(int idx);
std::string upper_cmd(const std::string &tok);
bool has_args(const std::vector<std::string> &args, size_t need);

void init_state(State &st);
User *find_user(State &st, const std::string &uid);
Exercise *find_exercise(State &st, const std::string &eid);
User &add_user(State &st, const std::string &uid, int level);
Exercise &add_exercise(State &st, const std::string &eid, int skill, int difficulty);
bool drop_last_user(State &st);
bool drop_last_exercise(State &st);
void append_log(State &st, const LogRecord &rec);
bool drop_last_log(State &st, LogRecord &out);
int recompute_best(const State &st, const std::string &uid);
long long total_points(const State &st);

long long awarded_points(int base, int score);
std::vector<std::string> cmd_user(State &st, std::vector<UndoEntry> &stack,
                                  const std::vector<std::string> &args);
std::vector<std::string> cmd_exercise(State &st, std::vector<UndoEntry> &stack,
                                      const std::vector<std::string> &args);
std::vector<std::string> cmd_log(State &st, std::vector<UndoEntry> &stack,
                                 const std::vector<std::string> &args);
std::vector<std::string> cmd_goal(State &st, std::vector<UndoEntry> &stack,
                                  const std::vector<std::string> &args);

void record_undo(std::vector<UndoEntry> &stack, int kind,
                 const std::string &uid, int prev);
int undo_last(State &st, std::vector<UndoEntry> &stack);

long long avg_of(long long total, long long count);
int met_flag(const User &user);
std::string user_line(const User &user);
std::string skill_line(const std::string &name, long long attempts,
                       long long points, long long score_sum);
std::string global_stats_line(const State &st);
std::string rank_line(int pos, const User &user, const SkillSlot &slot);

std::string query_skill(const State &st, int skill);
std::vector<std::string> query_user(const State &st, const std::string &uid);
std::vector<std::string> query_command(const State &st,
                                       const std::vector<std::string> &args);

std::vector<Candidate> collect_candidates(const State &st, int skill);
bool compare_candidates(const Candidate &a, const Candidate &b);
std::vector<std::string> rank_command(const State &st,
                                      const std::vector<std::string> &args);

std::vector<std::string> dispatch(State &st, std::vector<UndoEntry> &stack,
                                  const std::vector<std::string> &tokens);

#endif
