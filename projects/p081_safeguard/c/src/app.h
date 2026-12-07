#ifndef SAFEGUARD_APP_H
#define SAFEGUARD_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 256
#define HISTORY_LIMIT 64
#define ID_LIMIT 16
#define TOKEN_LIMIT 16
#define TOKEN_LENGTH 24

typedef struct {
    char id[ID_LIMIT + 1];
    int trust;
    int risk;
    int status;
    int scans;
    int last_sev;
} Device;

typedef struct {
    Device items[MAX_DEVICES];
    int count;
} State;

typedef struct {
    State snapshots[HISTORY_LIMIT];
    int depth;
} History;

typedef struct {
    bool ok;
    char line[128];
} Outcome;

typedef struct {
    char items[TOKEN_LIMIT][TOKEN_LENGTH];
    int count;
} Tokens;

void parse_tokens(const char *line, Tokens *tokens);
bool parse_is_id(const char *value);
bool parse_ranged(const char *text, int low, int high, int *value,
                  bool allow_negative);

void store_init(State *state);
int store_status_for(int risk, int trust);
void store_refresh(Device *device);
void store_make(Device *device, const char *id, int trust);
Device *store_find(State *state, const char *id);
int store_count(const State *state);
void store_snapshot(State *destination, const State *source);
void store_restore(State *destination, const State *source);
void store_format(const Device *device, char *out, size_t capacity);

void history_init(History *history);
int history_depth(const History *history);
bool history_has_undo(const History *history);
void history_push(History *history, const State *saved);
int history_undo(History *history, State *state);

Outcome mutations_create(State *state, const char *id, int trust);
Outcome mutations_scan(State *state, const char *id, int severity, int duration);
Outcome mutations_patch(State *state, const char *id, int delta);

int query_at_risk(State *state, int minimum_risk, Device **selected, int capacity);
int query_all(State *state, Device **selected, int capacity);
int query_count_status(const State *state, int status);

int ranking_compare(const Device *left, const Device *right);
void ranking_sort(Device **devices, int count);
int ranking_top(Device **devices, int count, int limit);

void analytics_stats(const State *state, char *out, size_t capacity);

int execute(State *state, History *history, const Tokens *tokens,
            char *output, size_t capacity);
int app_run(void);

#endif
