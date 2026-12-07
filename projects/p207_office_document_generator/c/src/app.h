#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DOCS 64
#define MAX_BLOCKS 256
#define MAX_ID 17
#define MAX_TITLE 25
#define MAX_TYPE 8
#define MAX_KIND 8
#define MAX_STYLE 8
#define MAX_TOKEN 64
#define MAX_TOKENS 16

typedef struct {
    char id[MAX_ID];
    char kind[MAX_KIND];
    int units;
    char heading[MAX_TITLE];
} Block;

typedef struct {
    char id[MAX_ID];
    char type[MAX_TYPE];
    char title[MAX_TITLE];
    char style[MAX_STYLE];
    Block blocks[MAX_BLOCKS];
    int block_count;
} Doc;

typedef struct {
    Doc docs[MAX_DOCS];
    int doc_count;
} State;

typedef struct {
    int kind;
    char label[MAX_TYPE];
    char doc_id[MAX_ID];
    char sec_id[MAX_ID];
    int prev_units;
    Block block;
    int index;
    char prev_style[MAX_STYLE];
} HistoryEntry;

typedef struct {
    HistoryEntry *items;
    int depth;
    int capacity;
} History;

typedef struct {
    int docs;
    int blocks;
    int units;
    int mean;
    int median;
    int outliers;
} StatLine;

typedef struct {
    char id[MAX_ID];
    int score;
} RankEntry;

extern const char *ERR_SYNTAX;
extern const char *ERR_ID;
extern const char *ERR_TYPE;
extern const char *ERR_ARG;
extern const char *ERR_DUP;
extern const char *ERR_NOENT;
extern const char *ERR_LIMIT;
extern const char *ERR_STATE;

int is_space_char(char ch);
int split_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_units(const char *text, int low, int high, int *out);
int valid_id(const char *text);
int valid_title(const char *text);
int valid_type(const char *text);
int valid_kind(const char *text);
int valid_style(const char *text);
int is_command(const char *verb);

void init_state(State *state);
Doc *find_doc(State *state, const char *id);
Block *find_block(Doc *doc, const char *id);
int block_cost(const char *kind, int units);
int doc_cost(const Doc *doc);
int doc_score(const Doc *doc);
int page_capacity(const Doc *doc);
void append_doc(State *state, Doc *doc);
void remove_doc(State *state, const char *id);
void copy_text(char *dst, const char *src, size_t size);

const char *apply_doc(State *state, char tokens[][MAX_TOKEN], int count);
const char *apply_add(State *state, char tokens[][MAX_TOKEN], int count);
const char *apply_edit(State *state, char tokens[][MAX_TOKEN], int count);
const char *apply_del(State *state, char tokens[][MAX_TOKEN], int count);
const char *apply_layout(State *state, char tokens[][MAX_TOKEN], int count);
const char *apply_verb(State *state, const char *verb, char tokens[][MAX_TOKEN], int count);

void history_init(History *history);
void history_free(History *history);
int history_capture(State *state, const char *verb, char tokens[][MAX_TOKEN], int count,
                    HistoryEntry *entry);
int history_push(History *history, const HistoryEntry *entry);
int history_undo(History *history, State *state, const char **label);
int history_depth(const History *history);

int paginate_pages(const Doc *doc, int *pages, int max_pages);
char *format_page(const Doc *doc);
int collect_costs(State *state, int *costs, int max_costs);
int docs_of_type(State *state, const char *type, Doc **out, int max_docs);

int rank_docs(State *state, const char *type, int limit, RankEntry *out, int max_entries);

StatLine summarize(State *state);
void format_stats(const StatLine *stats, char *out, size_t size);

#endif
