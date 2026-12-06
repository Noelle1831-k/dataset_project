#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_NOTES 200
#define MAX_LINKS 4000
#define MAX_TEXT 32
#define MAX_HISTORY 4000
#define MAX_TOKENS 16

typedef struct Note {
    int id;
    char title[MAX_TEXT + 1];
    char tag[MAX_TEXT + 1];
    int score;
    int nbrs[MAX_NOTES];
    int degree;
} Note;

typedef struct Action {
    char kind[16];
    int id;
    char title[MAX_TEXT + 1];
    char tag[MAX_TEXT + 1];
    int score;
    int a;
    int b;
    int neighbors[MAX_NOTES];
    int neighbor_count;
} Action;

typedef struct Store {
    Note notes[MAX_NOTES];
    int note_count;
    int link_count;
} Store;

typedef struct History {
    Action items[MAX_HISTORY];
    int count;
} History;

int split_tokens(char *line, char **tokens, int capacity);
bool parse_strict_int(const char *token, long long *value);
bool parse_id(const char *token, int *value);
bool parse_score(const char *token, int *value);
bool parse_positive(const char *token, int *value);
bool valid_text(const char *token);
void copy_text(char *destination, const char *source);
bool parse_note_fields(char **tokens, int *id, char *title, char *tag, int *score,
                       const char **error);

void store_init(Store *store);
Note *store_find(Store *store, int id);
int store_size(Store *store);
int store_add_note(Store *store, int id, const char *title, const char *tag, int score);
int store_remove_note(Store *store, int id, int *removed, int *removed_count);
int store_has_link(Store *store, int first, int second);
int store_add_link(Store *store, int first, int second);
int store_remove_link(Store *store, int first, int second);
int store_degree(Store *store, int id);

void history_init(History *history);
void action_init(Action *action, const char *kind, int id);
void history_push(History *history, const Action *action);
bool history_pop(History *history, Action *out);

void add_note(Store *store, History *history, int id, const char *title, const char *tag, int score);
void update_note(Store *store, History *history, int id, const char *title, const char *tag, int score);
void delete_note(Store *store, History *history, int id);
void link_notes(Store *store, History *history, int first, int second);
void unlink_notes(Store *store, History *history, int first, int second);
void undo(Store *store, History *history);

bool note_less(const Note *left, const Note *right);
void sort_notes(Note **items, int count);
int top_k(Note **source, int count, int limit, Note **destination);

void query_note(Store *store, int id);
void query_list(Store *store, const char *tag);
void query_rank(Store *store, int limit);
void query_path(Store *store, int first, int second);
void query_suggest(Store *store, int id, int limit);
void query_stats(Store *store);

int component_count(Store *store);
int truncated_mean(int total, int count);
long long density_ppm(int note_count, int link_count);
void print_stats(Store *store);

#endif
