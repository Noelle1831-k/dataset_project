#ifndef P478_APP_H
#define P478_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MEMBER_LIMIT 100
#define VITAL_LIMIT 5000
#define GOAL_LIMIT 500
#define EVENT_LIMIT 2000
#define HISTORY_LIMIT 1000
#define TOKEN_MAX 64
#define MAX_TOKENS 8

typedef struct Member {
    char id[17];
    char name[17];
    int age;
    bool used;
} Member;

typedef struct Vital {
    char mid[17];
    char kind[4];
    int value;
    int seq;
    bool used;
} Vital;

typedef struct Goal {
    char mid[17];
    char kind[4];
    int target;
    int deadline;
    bool used;
} Goal;

typedef struct Event {
    char eid[13];
    char mid[17];
    int day;
    char type[2];
    int duration;
    bool done;
    int done_day;
    bool used;
} Event;

typedef struct HistoryEntry {
    char type[8];
    char mid[17];
    char name[17];
    char kind[4];
    char eid[13];
    int age;
    int old_age;
    int old_target;
    int old_deadline;
    bool had_old;
    int seq;
} HistoryEntry;

typedef struct Store {
    Member members[MEMBER_LIMIT];
    Vital vitals[VITAL_LIMIT];
    Goal goals[GOAL_LIMIT];
    Event events[EVENT_LIMIT];
    HistoryEntry history[HISTORY_LIMIT];
    int member_count;
    int vital_count;
    int goal_count;
    int event_count;
    int history_count;
    int seq;
} Store;

typedef struct EventStats {
    int total;
    int done;
    int open;
    Event *next;
} EventStats;

typedef struct GoalCounts {
    int total;
    int met;
    int pending;
    int nodata;
} GoalCounts;

typedef struct BpCounts {
    int normal;
    int elevated;
    int hypertension;
    int na;
} BpCounts;

typedef struct Candidate {
    char mid[17];
    int value;
} Candidate;

int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
bool is_quit_line(const char *line);
bool is_member_id(const char *text);
bool is_event_id(const char *text);
bool is_person_name(const char *text);
bool parse_int_text(const char *text, int *value);

void init_store(Store *st);
Member *find_member(Store *st, const char *mid);
Event *find_event(Store *st, const char *eid);
Goal *find_goal(Store *st, const char *mid, const char *kind);
bool latest_vital(Store *st, const char *mid, const char *kind, int *value);
bool member_has_data(Store *st, const char *mid);
int next_sequence(Store *st);
int members_sorted(Store *st, Member **out, int cap);
int all_events_sorted(Store *st, Event **out, int cap);
int events_for_member(Store *st, const char *mid, Event **out, int cap);

void push_history(Store *st, const HistoryEntry *entry);
void undo_last(Store *st);

bool kind_valid(const char *kind);
bool value_in_range(const char *kind, int value);
void member_add(Store *st, char tokens[][TOKEN_MAX], int count);
void member_set(Store *st, char tokens[][TOKEN_MAX], int count);
void member_del(Store *st, char tokens[][TOKEN_MAX], int count);
void vital_add(Store *st, char tokens[][TOKEN_MAX], int count);
void goal_set(Store *st, char tokens[][TOKEN_MAX], int count);
void event_add(Store *st, char tokens[][TOKEN_MAX], int count);
void event_complete(Store *st, char tokens[][TOKEN_MAX], int count);

EventStats event_stats(Event **events, int count);
const char *bp_category(bool has_sys, int sys_value, bool has_dia, int dia_value);
const char *goal_state(const char *kind, bool has_latest, int latest, int target);
int metric_candidates(Store *st, const char *kind, Candidate *out, int cap);
GoalCounts goal_counts(Store *st);
BpCounts bp_counts(Store *st);
EventStats event_totals(Store *st);

int bmi_value(bool has_weight, int weight, bool has_height, int height);
void report_member(Store *st, const char *mid);
void report_all(Store *st);
void top_report(Store *st, const char *kind, int limit);

#endif
