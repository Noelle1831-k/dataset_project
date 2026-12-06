#ifndef APP_H
#define APP_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GOAL_MAX 64
#define SESSION_MAX 256
#define WORD_MAX 128
#define HISTORY_MAX 200
#define LINE_MAX_LEN 1024
#define ARG_MAX 16

typedef struct {
    int id;
    int target;
} Goal;

typedef struct {
    int id;
    int gid;
    int minutes;
    int day;
} Session;

typedef struct {
    int id;
    int gid;
    int mastery;
    char term[33];
} Word;

typedef struct {
    Goal goals[GOAL_MAX];
    int goal_count;
    Session sessions[SESSION_MAX];
    int session_count;
    Word words[WORD_MAX];
    int word_count;
} State;

typedef struct {
    State state;
    char action[16];
} Snapshot;

typedef struct {
    Snapshot entries[HISTORY_MAX];
    int count;
} History;

typedef struct {
    int gid;
    int progress;
    long long minutes;
} RankRow;

int split_args(char *line, char *args[], int max_args);
int parse_int(const char *text, int *value);
int in_range(int value, int low, int high);
int valid_term(const char *text);
int require_argc(int argc, int expected);

void init_state(State *state);
Goal *find_goal(State *state, int gid);
Session *find_session(State *state, int sid);
Word *find_word(State *state, int wid);
int add_goal(State *state, int gid, int target);
int add_session(State *state, int sid, int gid, int minutes, int day);
int upsert_word(State *state, int wid, int gid, const char *term, int mastery);

const char *set_goal(State *state, History *history, int gid, int target);
const char *create_session(State *state, History *history, int sid, int gid, int minutes, int day);
const char *put_word(State *state, History *history, int wid, int gid, const char *term, int mastery);
const char *remove_goal(State *state, History *history, int gid);
const char *remove_session(State *state, History *history, int sid);
const char *remove_word(State *state, History *history, int wid);

void restore_state(State *target, const State *source);
void remember(History *history, const State *state, const char *action);
int history_depth(const History *history);
const char *peek_action(const History *history);
int undo(History *history, State *state, char *action);

int progress_bps(long long total_minutes, int target);
long long all_minutes(const State *state, int gid);
void word_average(const State *state, int gid, int *count, int *average);
void query_goal(State *state, int gid, int low, int high);
int rank_goals(State *state, int limit);

#endif
