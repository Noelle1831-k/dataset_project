#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NOTE_LIMIT 12
#define TOKEN_LIMIT 64

typedef struct {
    int ident;
    int *notes;
    int length;
} Session;

typedef struct {
    Session **items;
    int count;
    int capacity;
} Store;

typedef struct {
    char action[8];
    int ident;
    int *notes;
    int length;
    int has_notes;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    int count;
    int capacity;
} History;

typedef struct {
    int ident;
    int tonic;
    char mode[8];
    int score;
    int confidence;
    int inside;
    int total_notes;
} KeyResult;

typedef struct {
    int count;
    int notes;
    int distinct;
    int average;
    int median;
    int minimum;
    int maximum;
    int major;
    int minor;
} KeyStats;

int parse_integer(const char *token, int *value);
int parse_positive(const char *token, int *value);
int parse_pitch(const char *token, int *pitch);
int parse_notes(char **tokens, int count, int *notes, int maximum);
const char *pitch_name(int pitch);

void store_init(Store *store);
void store_free(Store *store);
int store_count(const Store *store);
int store_has(const Store *store, int ident);
Session *store_get(Store *store, int ident);
int store_insert(Store *store, int ident, const int *notes, int length);
int store_update(Store *store, int ident, const int *notes, int length);
int store_remove(Store *store, int ident, int *out_notes, int *out_length);
void store_clear(Store *store);

void history_init(History *history);
void history_free(History *history);
int history_push(History *history, const char *action, int ident,
                 const int *notes, int length, int has_notes);
int history_undo(History *history, Store *store, char *action, int *ident);
int history_depth(const History *history);

const char *add_session(Store *store, History *history, int ident,
                        const int *notes, int length);
const char *update_session(Store *store, History *history, int ident,
                           const int *notes, int length);
const char *delete_session(Store *store, History *history, int ident);

Session **collect_sessions(const Store *store, int *count_out);
Session *query_lookup(Store *store, int ident);
int note_count(const Session *session);
int distinct_count(const int *notes, int length);
int occurrences(const int *notes, int length, int pitch);

KeyResult candidate_score(const int *notes, int length, int tonic,
                          const char *mode);
KeyResult analyze_notes(const int *notes, int length);
KeyResult *rank_collections(Store *store, int limit, int *count_out);
void format_key(const KeyResult *result, char *output, size_t capacity);

KeyStats statistics(const Store *store);
void format_stats(const KeyStats *stats, char *output, size_t capacity);

int dispatch(char **tokens, int token_count, Store *store, History *history);

#endif
