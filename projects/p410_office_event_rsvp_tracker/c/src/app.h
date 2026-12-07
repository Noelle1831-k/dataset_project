#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_GUESTS 300
#define MAX_ACTIONS 1600
#define STATUS_YES 0
#define STATUS_NO 1
#define STATUS_MAYBE 2
#define STATUS_PENDING 3
#define ACT_EVENT 1
#define ACT_INVITE 2
#define ACT_RSVP 3

typedef struct {
    char id[13];
    int tier;
    int status;
    int party;
    int ts;
} Guest;

typedef struct {
    char id[17];
    char name[25];
    int capacity;
    int start;
    Guest guests[MAX_GUESTS];
    int guest_count;
} Event;

typedef struct {
    int kind;
    char eid[17];
    char guest[13];
    int prev_status;
    int prev_party;
    int prev_ts;
} Action;

typedef struct {
    Event events[MAX_EVENTS];
    int event_count;
    Action actions[MAX_ACTIONS];
    int action_count;
} State;

typedef struct {
    int yes;
    int no;
    int maybe;
    int pending;
    int headcount;
    int max_party;
} Tally;

int read_line(FILE *input, char **buffer, size_t *cap);
int split_tokens(char *line, char **parts, int cap);
int is_blank(const char *line);
bool is_name_token(const char *text, int limit);
bool parse_int(const char *text, long long low, long long high, long long *out);
int status_index(const char *text);
int parse_status(const char *text, bool allow_pending);
const char *status_name(int index);

void state_init(State *state);
void copy_text(char *dst, size_t size, const char *src);
Event *find_event(State *state, const char *eid);
Guest *find_guest(Event *event, const char *gid);
bool add_event(State *state, const Event *event);
bool remove_event(State *state, const char *eid);
bool add_guest(Event *event, const Guest *guest);
bool remove_guest(Event *event, const char *gid);

void handle_event(State *state, char **parts, int count);
void handle_invite(State *state, char **parts, int count);
void handle_rsvp(State *state, char **parts, int count);

void push_action(State *state, const Action *action);
bool apply_inverse(State *state, const Action *action);
int undo(State *state, int count);
void handle_undo(State *state, char **parts, int count);

void handle_list(State *state, char **parts, int count);
void handle_rank(State *state, char **parts, int count);

void tally_event(const Event *event, Tally *tally);
int safe_ratio(int numerator, int denominator, int scale);
void stats_line(const Event *event);
void handle_stats(State *state, char **parts, int count);
void handle_cal(State *state, char **parts, int count);

#endif
