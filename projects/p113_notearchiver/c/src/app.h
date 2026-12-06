#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NOTES 512
#define MAX_TAGS 4
#define MAX_HISTORY 32
#define MAX_TOKENS 8
#define TOKEN_LEN 32
#define NAME_LEN 24
#define MAX_ID 1000000000
#define MAX_SCORE 100
#define NAME_LIMIT 20

typedef struct {
    int id;
    char notebook[NAME_LEN];
    int score;
    char tags[MAX_TAGS][NAME_LEN];
    int tag_count;
    int archived;
} Note;

typedef struct {
    Note notes[MAX_NOTES];
    int count;
} State;

typedef struct {
    State snapshots[MAX_HISTORY];
    int count;
} History;

typedef struct {
    State state;
    History history;
} App;

typedef struct {
    int total;
    int archived;
    int active;
    int average;
    int maximum;
    int tags;
} Stats;

void app_init(App *app);
int tokenize_line(char *line, char tokens[MAX_TOKENS][TOKEN_LEN]);
int parse_uint(const char *text, int *value);
int parse_id(const char *text, int *value);
int valid_name(const char *text);
int score_in_range(int value);

int find_note_index(const State *state, int note_id);
Note *find_note(State *state, int note_id);
int has_tag(const Note *note, const char *tag);
void make_note(Note *dest, int note_id, const char *notebook, int score,
               const char *tag);
int notes_in_notebook(State *state, const char *notebook, Note **out, int cap);

void push_history(App *app);
int undo_last(App *app);

const char *mutate_add(App *app, int note_id, const char *notebook, int score,
                       const char *tag);
const char *mutate_archive(App *app, int note_id);
const char *mutate_restore(App *app, int note_id);
const char *mutate_tag(App *app, int note_id, const char *tag);

int note_matches(const Note *note, const char *tag, int minimum);
int search_archived(State *state, const char *tag, int minimum, Note **out,
                    int cap);
int count_archived(State *state, const char *notebook);
int count_active(State *state, const char *notebook);

void rank_matches(Note **notes, int count);
Stats compute_stats(State *state, const char *notebook);
void format_stats(const Stats *stats, char *output, size_t cap);

void dispatch(char tokens[MAX_TOKENS][TOKEN_LEN], int count, App *app);

#endif
