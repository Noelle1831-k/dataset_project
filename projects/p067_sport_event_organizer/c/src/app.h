#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 64
#define MAX_TEAMS 16
#define MAX_ACTIONS 512
#define FIELD_SIZE 32

enum ActionKind {
    ACTION_ADD = 1,
    ACTION_REGISTER = 2,
    ACTION_ASSIGN = 3,
    ACTION_RESULT = 4,
    ACTION_REMOVE = 5
};

typedef struct Event {
    int id;
    char sport[FIELD_SIZE];
    int date;
    char location[FIELD_SIZE];
    int capacity;
    int total_players;
    int team_ids[MAX_TEAMS];
    int team_count;
    char referee[FIELD_SIZE];
    int played;
    int home_score;
    int away_score;
} Event;

typedef struct Store {
    Event events[MAX_EVENTS];
    int event_count;
} Store;

typedef struct Action {
    int kind;
    int event_id;
    int team_id;
    int players;
    Event snapshot;
} Action;

typedef struct History {
    Action records[MAX_ACTIONS];
    int count;
} History;

int split_line(char *line, char *tokens[], int max_tokens);
int parse_integer(const char *text, long long *value);
int valid_word(const char *text);
int in_range(long long value, long long low, long long high);

void store_reset(Store *state);
int store_find_index(const Store *state, int event_id);
Event *store_get(Store *state, int event_id);
int store_add(Store *state, int event_id, const char *sport, int date,
              const char *location, int capacity);
int store_remove(Store *state, int event_id);
int store_restore(Store *state, const Event *snapshot);
int store_team_index(const Event *event, int team_id);
int store_add_team(Event *event, int team_id, int players);
int store_remove_team(Event *event, int team_id, int players);

const char *mut_add(Store *state, int event_id, const char *sport, int date,
                    const char *location, int capacity);
const char *mut_register(Store *state, int event_id, int team_id, int players);
const char *mut_assign(Store *state, int event_id, const char *referee);
const char *mut_result(Store *state, int event_id, int home_score, int away_score);
const char *mut_remove(Store *state, int event_id, Event *snapshot);

void history_clear(History *journal);
void history_record_add(History *journal, int event_id);
void history_record_register(History *journal, int event_id, int team_id, int players);
void history_record_assign(History *journal, int event_id);
void history_record_result(History *journal, int event_id);
void history_record_remove(History *journal, const Event *snapshot);
int history_undo(History *journal, Store *state);

const char *query_status(const Event *event);
int query_filter(const Store *state, const char *mode, const char *text_arg,
                 int date_arg, int *output, int max_output);
void query_print_event(const Event *event);

void rank_indices(const Store *state, int *indices, int count);
int rank_top_played(const Store *state);

void analytics_print_stats(const Store *state);

#endif
