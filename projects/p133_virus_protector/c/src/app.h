#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STATUS_DETECTED 0
#define STATUS_QUARANTINED 1
#define STATUS_REMOVED 2
#define STATUS_ALL 3
#define MAX_THREATS 4000
#define MAX_HISTORY 8000
#define MAX_TOKEN 64
#define MAX_TOKENS 12
#define OUTPUT_CAP 8192

typedef struct {
    char ident[20];
    char name[28];
    int severity;
    long long size;
    int status;
} Threat;

typedef struct {
    Threat records[MAX_THREATS];
    int count;
} Store;

typedef struct {
    bool created;
    char ident[20];
    Threat before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    Store *store;
    History *history;
} Mutations;

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int capacity);
bool valid_id(const char *text);
bool valid_name(const char *text);
bool parse_int_strict(const char *text, long long *value);
bool parse_severity(const char *text, int *value);
bool parse_size(const char *text, long long *value);
int parse_status(const char *text);
bool parse_limit(const char *text, int *value);
const char *status_name(int status);

void store_init(Store *store);
bool store_contains(const Store *store, const char *ident);
Threat *store_find(Store *store, const char *ident);
Threat *store_add(Store *store, const char *ident, const char *name, int severity, long long size);
void store_drop(Store *store, const char *ident);
void store_restore(Store *store, const Threat *threat);
int store_total(const Store *store);

void history_init(History *history);
void history_record_create(History *history, const char *ident);
void history_record_change(History *history, const Threat *threat);
bool history_can_undo(const History *history, int count);
bool history_undo(History *history, Store *store, int count);

void mutations_init(Mutations *mutations, Store *store, History *history);
void mutations_scan(Mutations *mutations, const char *ident, const char *name, int severity,
                    long long size, char *out, size_t capacity);
void mutations_update(Mutations *mutations, const char *ident, int severity, long long size,
                      char *out, size_t capacity);
void mutations_isolate(Mutations *mutations, const char *ident, char *out, size_t capacity);
void mutations_purge(Mutations *mutations, const char *ident, char *out, size_t capacity);
void mutations_undo(Mutations *mutations, int count, char *out, size_t capacity);

bool comes_before(const Threat *left, const Threat *right);
void rank_threats(Threat *items, int count);
void apply_top_k(Threat *items, int *count, int limit);

int select_status(const Store *store, int status, Threat *out, int capacity);
void query_audit(const Store *store, int status, int limit, char *out, size_t capacity);
void analytics_summary(const Store *store, char *out, size_t capacity);

#endif
