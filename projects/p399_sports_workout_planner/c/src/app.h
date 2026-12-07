#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXERCISES 500
#define MAX_ACTIONS 1000
#define TOKEN_MAX 64
#define ID_MAX 17
#define KIND_MAX 13
#define OUT_MAX 128
#define MAX_LINES 512

typedef struct {
    char id[ID_MAX];
    char type[KIND_MAX];
    int sets;
    int reps;
    int load;
    int duration;
    int sessions;
    int total_reps;
    int rpe_max;
} Exercise;

typedef struct {
    char kind[8];
    char id[ID_MAX];
    int has_snap;
    Exercise snap;
} Action;

typedef struct {
    int ready;
    char sport[12];
    char goal[12];
    int target;
    int count;
    int history_count;
    Exercise exercises[MAX_EXERCISES];
    Action history[MAX_ACTIONS];
} State;

typedef struct {
    char mode[8];
    char type[KIND_MAX];
    int has_type;
    char error[12];
} QuerySpec;

typedef struct {
    int total;
    long long planned;
    int done;
    int sessions;
    long long reps;
    int avg;
    int target;
    int progress;
    char top[ID_MAX];
} Summary;

extern const char *const SPORTS[5];
extern const char *const GOALS[4];
extern const char *const TYPES[3];

int split_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int parse_int(const char *token, long *out);
int in_range(const char *token, int low, int high, int *out);
int parse_id(const char *token, char *out);
int parse_choice(const char *token, const char *const *choices, int count,
                 char *out);
void copy_text(char *dst, size_t cap, const char *src);
void parse_query_mode(char tokens[][TOKEN_MAX], int count, QuerySpec *spec);

void blank_state(State *state);
Exercise create_record(const char *ex_id, const char *kind, int sets_count,
                       int reps, int load, int duration);
Exercise *lookup_exercise(State *state, const char *ex_id);
int insert_exercise(State *state, const Exercise *record);
int delete_exercise(State *state, const char *ex_id);
int sorted_indices(const State *state, int indices[]);
void restore_exercise(Exercise *target, const Exercise *snapshot);

void record_action(State *state, const char *kind, const char *ex_id,
                   const Exercise *snapshot);
int undo_action(State *state, char *kind, char *ex_id);

int base_score(const Exercise *record);
int record_score(const Exercise *record);
int ordered_records(State *state, Exercise *out[]);
int top_records(State *state, int limit, Exercise *out[]);
Exercise *best_record(State *state);

Summary summarize(State *state);
void format_stats(State *state, char *out);
int recovery_days(State *state);
int format_tips(State *state, char lines[][OUT_MAX]);

void init_planner(State *state, char tokens[][TOKEN_MAX], int count, char *out);
void add_exercise(State *state, char tokens[][TOKEN_MAX], int count, char *out);
void update_exercise(State *state, char tokens[][TOKEN_MAX], int count, char *out);
void remove_exercise(State *state, char tokens[][TOKEN_MAX], int count, char *out);
void log_session(State *state, char tokens[][TOKEN_MAX], int count, char *out);

void format_item(const Exercise *record, char *out);
int render_list(State *state, const QuerySpec *spec, char lines[][OUT_MAX]);
int render_top(State *state, const char *token, char lines[][OUT_MAX]);
int execute_query(State *state, char tokens[][TOKEN_MAX], int count,
                  char lines[][OUT_MAX]);

#endif
