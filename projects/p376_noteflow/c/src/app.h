#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 24
#define MAX_TITLE 32
#define MAX_TOKENS 8
#define HISTORY_LIMIT 32
#define TEMPLATE_COUNT 3
#define COLOR_COUNT 5
#define FONT_COUNT 3

#define ACT_ADD 1
#define ACT_EDIT 2
#define ACT_REMOVE 3
#define ACT_LINK 4

typedef struct {
    bool alive;
    char id[MAX_ID + 1];
    char title[MAX_TITLE + 1];
    int tmpl;
    int color;
    int font;
    int priority;
} Note;

typedef struct {
    Note *slots;
    int cap;
    int len;
    int live;
    unsigned char *adj;
} Store;

typedef struct {
    int act;
    char id[MAX_ID + 1];
    char other[MAX_ID + 1];
    int prev;
    Note note;
    int nbr_count;
    char (*nbrs)[MAX_ID + 1];
} HistEntry;

typedef struct {
    HistEntry entries[HISTORY_LIMIT];
    int len;
} History;

typedef struct {
    Store store;
    History history;
} State;

typedef struct {
    char id[MAX_ID + 1];
    int depth;
    int score;
    int degree;
    int priority;
} FlowNode;

extern const char *const TEMPLATE_NAMES[TEMPLATE_COUNT];
extern const char *const COLOR_NAMES[COLOR_COUNT];
extern const char *const FONT_NAMES[FONT_COUNT];
extern const char *const FIELD_NAMES[5];

int parse_line(char *line, char **tokens, int max_tokens);
int parse_int(const char *text, int low, int high, int *out);
int valid_id(const char *text);
int valid_title(const char *text);
int enum_index(const char *text, const char *const *values, int size);
int parse_depth(const char *text, int *out);
int parse_mode(const char *text, int *out);
int validate_field(const char *field, const char *value, int *parsed,
                   const char **error);

void store_init(State *state);
void store_free(State *state);
int slot_of(State *state, const char *note_id);
Note *note_by_id(State *state, const char *note_id);
Note *note_at(State *state, int slot);
int neighbors_at(State *state, int slot, int *out);
int has_note(State *state, const char *note_id);
Note *add_note_raw(State *state, const Note *note);
void remove_note_raw(State *state, const char *note_id);
void set_link_raw(State *state, const char *first, const char *second, int mode);
int are_linked(State *state, const char *first, const char *second);
int degree_of(State *state, const char *note_id);
int note_count(State *state);
int edge_count(State *state);

void history_init(State *state);
void history_clear(State *state);
void history_record(State *state, const HistEntry *entry);
const char *undo_last(State *state);

void cmd_add(State *state, char **args, int argc);
void cmd_edit(State *state, char **args, int argc);
void cmd_remove(State *state, char **args, int argc);
void cmd_link(State *state, char **args, int argc);

int collect_flow(State *state, int origin_slot, int depth, FlowNode *items);
void cmd_flow(State *state, char **args, int argc);

int flow_score(const Note *note, int node_degree);
void sort_flow(FlowNode *items, int count);
void pick_hub(State *state, char *out_id, int *out_degree);

int connected_components(State *state);
void enum_counts(State *state, int field, int size, int *counts);
void cmd_stats(State *state, char **args, int argc);

int dispatch(State *state, char **tokens, int count);

#endif
