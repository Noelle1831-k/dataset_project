#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIDE_HOME 0
#define SIDE_AWAY 1
#define MAX_EVENTS 4096
#define NAME_CAP 17
#define MAX_INT_DIGITS 12
#define MAX_TOKENS 8
#define TOKEN_CAP 32

typedef struct {
    int seq;
    int side;
    int points;
    int tick;
} Event;

typedef struct {
    int count;
    char items[MAX_TOKENS][TOKEN_CAP];
} TokenList;

typedef struct {
    bool active;
    char home[NAME_CAP];
    char away[NAME_CAP];
    int period;
    int seq;
    int tick;
    int undone;
    int event_count;
    Event events[MAX_EVENTS];
} State;

void upper_copy(char *dst, const char *src, int cap);
void tokenize_line(const char *line, TokenList *out);
bool parse_int(const char *text, long long *out);
bool parse_bounded(const char *text, int low, int high, int *out);
bool valid_name(const char *text);
bool same_name(const char *left, const char *right);

void state_new(State *state);
void state_activate(State *state, const char *home, const char *away, int period);
const char *team_name(const State *state, int side);
int side_for_name(const State *state, const char *name);
void rename_team(State *state, int side, const char *name);
Event append_event(State *state, int side, int points, int tick);
int undo_events(State *state, int count);
int team_score(const State *state, int side);
int team_events(const State *state, int side);
const Event *last_event(const State *state);
int total_points(const State *state);

int parse_side(const char *text);
void handle_init(State *state, const TokenList *args);
void handle_team(State *state, const TokenList *args);
void handle_score(State *state, const TokenList *args);

bool parse_count(const TokenList *args, int *out);
void handle_undo(State *state, const TokenList *args);

void query_team_score(const State *state, const char *name);
void query_last(const State *state);
void query_range(const State *state, const TokenList *args);
void query_total(const State *state);
void handle_query(State *state, const TokenList *tokens);

void handle_rank(State *state, const TokenList *args);

void handle_stats(State *state, const TokenList *args);

void handle_state(State *state, const TokenList *args);
void dispatch(State *state, const TokenList *tokens);
void run_stream(void);

#endif
