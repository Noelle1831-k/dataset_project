#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 16
#define MAX_TITLE 40
#define MAX_WORDS 200
#define MAX_SONGS 12
#define MAX_HIST 16
#define WORD_LEN 32
#define LINE_CAP 8192
#define FIELD_CAP 2048
#define MAX_FIELDS 8

typedef struct {
    char id[MAX_ID + 1];
    char title[MAX_TITLE + 1];
    int nwords;
    int nlines;
    int line_end[MAX_WORDS];
    char words[MAX_WORDS][WORD_LEN];
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int count;
} Store;

typedef struct {
    Store snaps[MAX_HIST];
    int depth;
} History;

typedef struct {
    const char *word;
    int count;
} WordFreq;

int split_fields(char *line, char **fields, int max_fields);
int parse_int_strict(const char *text, long *out);
int parse_nonneg(const char *text, long *out);
int valid_id(const char *text);
void normalize_word(const char *token, char *out, int cap);
int parse_lyrics(const char *text, Song *song);

int store_size(const Store *store);
Song *store_get(Store *store, const char *id);
int store_put(Store *store, const Song *song);
int store_remove(Store *store, const char *id);
int store_all(Store *store, Song **out);
void store_snapshot(const Store *store, Store *out);
void store_restore(Store *store, const Store *saved);

int history_depth(const History *history);
void history_push(History *history, Store *store);
void history_drop(History *history);
int history_undo(History *history, Store *store, int steps);

void do_load(Store *store, History *history, char **args, int argc);
void do_append(Store *store, History *history, char **args, int argc);
void do_update(Store *store, History *history, char **args, int argc);
void do_delete(Store *store, History *history, char **args, int argc);
void do_undo(Store *store, History *history, char **args, int argc);
void do_list(Store *store, char **args, int argc);
void do_stats(Store *store, char **args, int argc);
void do_top(Store *store, char **args, int argc);
void do_rank(Store *store, char **args, int argc);

void out_err(const char *code);
int sentiment(const Song *song);
const char *theme(const Song *song);
void rhyme_scheme(const Song *song, char *out, int cap);
void longest_word(const Song *song, char *out, int cap);
int letter_count(const char *word);
int collect_freq(const Song *song, WordFreq *freqs, int cap);
int uniqueness_bp(const Song *song);
void best_word(const Song *song, char *word_out, int cap, int *count_out);

#endif
