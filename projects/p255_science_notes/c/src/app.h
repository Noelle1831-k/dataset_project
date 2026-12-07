#ifndef APP_H
#define APP_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define KEY_LEN 33
#define TEXT_LEN 128
#define MAX_BOOKS 32
#define MAX_NOTES 160
#define MAX_HISTORY 40
#define MAX_TOKENS 16
#define OUT_LEN 16384

typedef struct {
    char id[KEY_LEN];
    char subject[KEY_LEN];
    int count;
} Book;

typedef struct {
    char id[KEY_LEN];
    char book[KEY_LEN];
    char tag[KEY_LEN];
    int score;
    int marked;
    char text[TEXT_LEN];
} Note;

typedef struct {
    Book books[MAX_BOOKS];
    int book_count;
    Note notes[MAX_NOTES];
    int note_count;
} Store;

typedef struct {
    Store items[MAX_HISTORY];
    int count;
    int limit;
} History;

typedef struct {
    Note items[MAX_NOTES];
    int count;
} NoteList;

void parse_line(char *line, char *command, char **args, int *argc);
int parse_long(const char *text, long *value);
int valid_key(const char *text);
const char *score_arg(const char *text, int *value);
void text_arg(char **args, int count, int start, char *out, size_t cap);

void store_init(Store *store);
Book *find_book(Store *store, const char *id);
Note *find_note(Store *store, const char *id);
int add_book(Store *store, const char *id, const char *subject);
int add_note(Store *store, const char *id, const char *book, const char *tag,
             int score, const char *text);
void remove_note(Store *store, const char *id);
void clone_store(Store *dest, const Store *source);
void format_note(const Note *note, char *out, size_t cap);

void create_book(Store *store, char **args, int argc, char *out, size_t cap);
void create_note(Store *store, char **args, int argc, char *out, size_t cap);
void update_note(Store *store, char **args, int argc, char *out, size_t cap);
void delete_note(Store *store, char **args, int argc, char *out, size_t cap);
void toggle_mark(Store *store, char **args, int argc, char *out, size_t cap);

void history_push(History *history, const Store *store);
void history_discard(History *history);
void history_undo(History *history, Store *store, char *out, size_t cap);

void find_notes(const Store *store, const char *tag, NoteList *result);
void notes_in_book(const Store *store, const char *book, NoteList *result);
void render_notes(const NoteList *notes, int limit, char *out, size_t cap);

int compare_rank(const void *left, const void *right);
void rank_notes(const Store *store, NoteList *result);
void top_notes(const Store *store, int count, NoteList *result);

void build_stats(const Store *store, char *out, size_t cap);
#endif
