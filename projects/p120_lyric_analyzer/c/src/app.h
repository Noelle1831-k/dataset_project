#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_LINES 128
#define MAX_TEXT 1024
#define MAX_GENRE 32
#define MAX_ID 24
#define MAX_WORD_LEN 64
#define MAX_FIELDS 128
#define MAX_HISTORY 4096
#define MAX_UNIQUE 2048
#define INT_LIMIT 2147483647

typedef struct {
    char id[MAX_ID + 1];
    char genre[MAX_GENRE + 1];
    char lines[MAX_LINES][MAX_TEXT];
    int line_count;
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int song_count;
} Store;

typedef struct {
    char kind[8];
    char song_id[MAX_ID + 1];
    int index;
    char old_text[MAX_TEXT];
} Action;

typedef struct {
    Action actions[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int split_fields(char *line, char *fields[], int max_fields);
void upper_ascii(char *value);
int normalize_token(const char *raw, char *out, int cap);
int normalize_words(char *parts[], int count, char *out, int cap);
int parse_integer(const char *token, int *value);
int positive_int(const char *token, int *value);
int valid_id(const char *value);

void store_init(Store *store);
Song *store_find(Store *store, const char *song_id);
Song *store_create(Store *store, const char *song_id, const char *genre);
int store_drop(Store *store, const char *song_id);
int store_add_line(Song *song, const char *text);
int store_set_line(Song *song, int index, const char *text);
int store_insert_line(Song *song, int index, const char *text);
int store_delete_line(Song *song, int index, char *out, int cap);
int store_pop_last(Song *song);

void mutations_create(Store *store, History *history, char *args[], int nargs,
                      char *out, int cap);
void mutations_add(Store *store, History *history, char *args[], int nargs,
                   char *out, int cap);
void mutations_set(Store *store, History *history, char *args[], int nargs,
                   char *out, int cap);
void mutations_del(Store *store, History *history, char *args[], int nargs,
                   char *out, int cap);

void history_record(History *history, const char *kind, const char *song_id,
                    int index, const char *old_text);
void history_undo(Store *store, History *history, char *out, int cap);

int query_matches(const char *text, const char *keyword);
void query_show(Store *store, char *args[], int nargs, FILE *stream);

int ranking_collect(const Song *song, WordCount *words, int cap);
int ranking_total_words(const Song *song);
void ranking_sort(WordCount *words, int count);

void analytics_median(const Song *song, int *value);
void analytics_sentiment(const Song *song, int *value);
char analytics_label(int index);
void analytics_rhyme(const Song *song, char *out, int cap);
void analytics_report(const Song *song, int limit, FILE *stream);

#endif
