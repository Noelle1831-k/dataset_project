#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TARGETS 64
#define MAX_HISTORY 128
#define MAX_TOKENS 10
#define TOKEN_LEN 32
#define ACTIVE 0
#define NEUTRALIZED 1

typedef struct {
    char id[17];
    int priority;
    int distance;
    int value;
    int status;
} Target;

typedef struct {
    int initialized;
    int wind;
    int visibility;
    int ammo;
    int alert;
    int score;
    int shots;
    int hits;
    int failed;
    int target_count;
    Target targets[MAX_TARGETS];
} State;

typedef struct {
    int count;
    State snapshots[MAX_HISTORY];
} History;

int tokenize(char *line, char tokens[][TOKEN_LEN], int max_tokens);
void uppercase_word(char *text);
int parse_integer(const char *text, int *out);
int valid_identifier(const char *text);
int within(int value, int low, int high);

void init_state(State *state);
void reset_state(State *state);
int find_target(const State *state, const char *target_id);
int add_target(State *state, const char *target_id, int priority,
               int distance, int value);
int active_count(const State *state);
int neutralized_count(const State *state);
int value_total(const State *state);
int active_value(const State *state);

void history_clear(History *history);
void history_record(History *history, const State *state);
int history_depth(const History *history);
int history_restore(History *history, State *state, int steps);

int parse_target_args(int argc, char tokens[][TOKEN_LEN], Target *parsed,
                      char *error);
void command_init(int argc, char tokens[][TOKEN_LEN], State *state,
                  History *history);
void command_add(int argc, char tokens[][TOKEN_LEN], State *state,
                 History *history);
void command_update(int argc, char tokens[][TOKEN_LEN], State *state,
                    History *history);
void command_shot(int argc, char tokens[][TOKEN_LEN], State *state,
                  History *history);

int rank_score(const Target *target);
int compare_targets(const void *left, const void *right);
void sort_targets(Target *targets, int count);
const Target *best_active(const State *state);

void command_query(int argc, char tokens[][TOKEN_LEN], const State *state);

int median_distance(const State *state);
void command_stats(int argc, char tokens[][TOKEN_LEN], const State *state);

#endif
