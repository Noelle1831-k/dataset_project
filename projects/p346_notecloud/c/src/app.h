#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 23
#define MAX_TITLE_LEN 31
#define MAX_TAGS 4
#define MAX_NOTEBOOKS 50
#define MAX_NOTES 1024
#define MAX_HISTORY 1024
#define MAX_TOKENS 16
#define OUT_LINES (MAX_NOTES + 2)
#define OUT_LEN 192

#define KIND_CREATE 0
#define KIND_EDIT 1
#define KIND_DELETE 2

typedef struct {
    char id[MAX_ID_LEN + 1];
    char name[MAX_TITLE_LEN + 1];
    int capacity;
    int note_count;
} Notebook;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char nb_id[MAX_ID_LEN + 1];
    char title[MAX_TITLE_LEN + 1];
    int body_len;
    int score;
    int tag_count;
    char tags[MAX_TAGS][MAX_ID_LEN + 1];
    bool synced;
    bool alive;
} Note;

typedef struct {
    Notebook notebooks[MAX_NOTEBOOKS];
    int nb_count;
    Note notes[MAX_NOTES];
    int note_count;
    int rev;
} Store;

typedef struct {
    int kind;
    Note snap;
} HistoryRecord;

typedef struct {
    HistoryRecord records[MAX_HISTORY];
    int depth;
} History;

typedef struct {
    char lines[OUT_LINES][OUT_LEN];
    int count;
} Out;

void copy_str(char *dst, size_t cap, const char *src);
bool is_ident(const char *tok, int limit);
bool parse_int(const char *tok, int lo, int hi, int *value);
bool parse_tags(const char *tok, char tags[MAX_TAGS][MAX_ID_LEN + 1], int *tag_count);
void tag_text(const char tags[MAX_TAGS][MAX_ID_LEN + 1], int tag_count, char *out, int out_len);
void out_init(Out *out);
void out_add(Out *out, const char *fmt, ...);

int store_nb_index(Store *st, const char *id);
Notebook *store_get_notebook(Store *st, const char *id);
bool store_has_note(Store *st, const char *id);
int store_note_index(Store *st, const char *id);
Note *store_get_note(Store *st, const char *id);
void store_add_notebook(Store *st, const char *id, const char *name, int capacity);
int store_add_note(Store *st, const Note *note);
Note *store_remove_note(Store *st, const char *id);
void store_restore_note(Store *st, const Note *note);
void store_restore_fields(Note *note, const Note *snap);
int store_alive_notes(Store *st, Note **out, int max);
int store_total_bytes(Store *st);

void history_init(History *hist);
bool history_is_full(History *hist);
int history_depth(History *hist);
bool history_push(History *hist, int kind, const Note *snap);
bool history_undo(History *hist, Store *st, int count);

void cmd_nb(Store *st, char **args, int argc, Out *out);
void cmd_note(Store *st, History *hist, char **args, int argc, Out *out);
void cmd_edit(Store *st, History *hist, char **args, int argc, Out *out);
void cmd_del(Store *st, History *hist, char **args, int argc, Out *out);
void cmd_undo(Store *st, History *hist, char **args, int argc, Out *out);
void cmd_sync(Store *st, char **args, int argc, Out *out);

void cmd_list(Store *st, char **args, int argc, Out *out);

int compare_notes(const void *pa, const void *pb);
void sort_notes(Note **notes, int count);
int build_ranking(Note **notes, int count, int limit);
void cmd_top(Store *st, char **args, int argc, Out *out);

void dominant_tag(Note **notes, int count, char *best, int *best_count);
int score_median(int *scores, int count);
void cmd_stats(Store *st, char **args, int argc, Out *out);

#endif
