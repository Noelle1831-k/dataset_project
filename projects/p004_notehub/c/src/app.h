#ifndef NOTEHUB_APP_H
#define NOTEHUB_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_TITLE 64
#define MAX_LINES 1000000
#define STORE_CAPACITY 1000
#define LANGUAGE_COUNT 8
#define OUTPUT_CAP 65536

typedef struct Note {
    char id[33];
    char title[65];
    char lang[8];
    char topic[65];
    int score;
    int lines;
} Note;

typedef struct Store {
    Note *items;
    int count;
    int capacity;
} Store;

typedef struct ChangePair {
    char id[33];
    int old_score;
} ChangePair;

typedef struct HistoryRecord {
    char kind[8];
    char id[33];
    int old_score;
    int old_lines;
    Note snapshot;
    ChangePair *changes;
    int change_count;
} HistoryRecord;

typedef struct History {
    HistoryRecord *records;
    int count;
    int capacity;
    int limit;
} History;

typedef struct Outcome {
    char message[160];
    int has_record;
    HistoryRecord record;
} Outcome;

typedef struct QuerySpec {
    char lang[8];
    char topic[65];
    int low;
    int high;
} QuerySpec;

typedef struct TopSpec {
    int limit;
    char lang[8];
} TopSpec;

extern const char *const LANGS[LANGUAGE_COUNT];

int is_token(const char *text);
int parse_integer(const char *text, int low, int high, int *value);
int parse_lang(const char *text, int wildcard, char *out, size_t cap);
int split_line(char *line, char **parts, int max_parts);
void command_name(const char *text, char *out, size_t cap);

void note_render(const Note *note, char *out, size_t cap);
int store_init(Store *store, int capacity);
void store_destroy(Store *store);
Note *store_get(Store *store, const char *ident);
int store_count(const Store *store);
const char *store_add(Store *store, const Note *note);
int store_remove(Store *store, const char *ident, Note *out);
int store_copy_all(const Store *store, Note *out, int max_count);
void store_language_counts(const Store *store, int *counts);

void outcome_init(Outcome *outcome);
void outcome_fail(Outcome *outcome, const char *code);
Outcome add_note(Store *store, char **parts, int count);
Outcome update_note(Store *store, char **parts, int count);
Outcome delete_note(Store *store, char **parts, int count);
Outcome batch_update(Store *store, char **parts, int count);

void history_init(History *history, int limit);
void history_destroy(History *history);
void history_remember(History *history, const HistoryRecord *record);
int history_empty(const History *history);
void history_undo(Store *store, History *history, char *out, size_t cap);

int validate_query(char **parts, int count, QuerySpec *spec, char *error);
int collect_notes(const Store *store, const char *lang, const char *topic,
                  int low, int high, Note *out, int max_count);
void render_query(Store *store, char **parts, int count, char *out, size_t cap);

int validate_top(char **parts, int count, TopSpec *spec, char *error);
int rank_compare(const void *left, const void *right);
void render_top(Store *store, char **parts, int count, char *out, size_t cap);

int score_median(const Store *store);
void summarize(const Store *store, char *out, size_t cap);

void execute_command(Store *store, History *history,
                     char **parts, int count, char *out, size_t cap);

#endif
