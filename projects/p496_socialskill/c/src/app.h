#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SKILL_COUNT 4
#define MAX_IDENT 16
#define MAX_TOKEN 64
#define MAX_TOKENS 8
#define MAX_USERS 512
#define MAX_EXERCISES 512
#define MAX_LOGS 4096
#define MAX_UNDO 256
#define MAX_LINE 1024

enum UndoKind {
    UNDO_NONE = 0,
    UNDO_USER = 1,
    UNDO_EXERCISE = 2,
    UNDO_LOG = 3,
    UNDO_GOAL = 4
};

typedef struct {
    int attempts;
    int points;
    long long score_sum;
} SkillSlot;

typedef struct {
    char uid[MAX_IDENT + 1];
    int level;
    int attempts;
    long long points;
    long long score_sum;
    int best;
    int goal;
    SkillSlot skills[SKILL_COUNT];
} User;

typedef struct {
    char eid[MAX_IDENT + 1];
    int skill;
    int difficulty;
    int base;
} Exercise;

typedef struct {
    char uid[MAX_IDENT + 1];
    char eid[MAX_IDENT + 1];
    int skill;
    int score;
    long long awarded;
} LogRecord;

typedef struct {
    int kind;
    char uid[MAX_IDENT + 1];
    int prev;
} UndoEntry;

typedef struct {
    UndoEntry items[MAX_UNDO];
    int count;
} UndoStack;

typedef struct {
    User users[MAX_USERS];
    int user_count;
    Exercise exercises[MAX_EXERCISES];
    int exercise_count;
    LogRecord logs[MAX_LOGS];
    int log_count;
} State;

typedef struct {
    const User *user;
    int skill;
} Candidate;

extern const char *const SKILL_NAMES[SKILL_COUNT];

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
bool is_ident(const char *tok);
bool parse_int(const char *tok, long long *out);
bool in_range(long long value, long long low, long long high);
int skill_index(const char *tok);
const char *skill_name(int idx);
bool cmd_is(const char *tok, const char *upper);
void copy_text(char *dst, const char *src, size_t width);

void init_state(State *st);
User *find_user(State *st, const char *uid);
Exercise *find_exercise(State *st, const char *eid);
User *add_user(State *st, const char *uid, int level);
Exercise *add_exercise(State *st, const char *eid, int skill, int difficulty);
bool drop_last_user(State *st);
bool drop_last_exercise(State *st);
bool append_log(State *st, const LogRecord *rec);
bool drop_last_log(State *st, LogRecord *out);
int recompute_best(const State *st, const char *uid);
long long total_points(const State *st);

long long awarded_points(int base, int score);
void cmd_user(State *st, UndoStack *stack, int argc, char **argv);
void cmd_exercise(State *st, UndoStack *stack, int argc, char **argv);
void cmd_log(State *st, UndoStack *stack, int argc, char **argv);
void cmd_goal(State *st, UndoStack *stack, int argc, char **argv);

void push_undo(UndoStack *stack, int kind, const char *uid, int prev);
int undo_last(State *st, UndoStack *stack);

long long avg_of(long long total, long long count);
int met_flag(const User *user);
void print_user_line(const User *user);
void print_skill_line(const char *name, long long attempts, long long points,
                      long long score_sum);
void print_global_stats(const State *st);

void print_query_skill(const State *st, int skill);
void print_query_user(const State *st, const char *uid);
void query_command(const State *st, int argc, char **argv);

int collect_candidates(const State *st, int skill, Candidate *out, int cap);
void rank_command(const State *st, int argc, char **argv);

void dispatch(State *st, UndoStack *stack, const char *cmd, int argc, char **argv);

#endif
