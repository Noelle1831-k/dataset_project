#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    STATUS_OK = 0,
    STATUS_ARG,
    STATUS_ID,
    STATUS_EXISTS,
    STATUS_NOENT,
    STATUS_RANGE,
    STATUS_EMPTY,
    STATUS_RANK,
    STATUS_UNDO,
    STATUS_CMD
} Status;

typedef struct {
    int doc_id;
    char *title;
    char **lines;
    int line_count;
    int line_cap;
} Doc;

typedef struct {
    Doc *docs;
    int count;
    int cap;
} Workspace;

typedef struct {
    int doc_id;
    bool existed;
    Doc snapshot;
} HistoryEntry;

typedef struct {
    HistoryEntry *items;
    int count;
    int cap;
} History;

typedef struct {
    int total;
    int line;
    int col;
} SearchResult;

typedef struct {
    int lines;
    int chars;
    int words;
    int longest;
    int indent;
    int empty;
    int score;
} Stats;

typedef struct {
    int score;
    int doc_id;
    const char *title;
} RankRow;

void strip_eol(char *line);
int line_blank(const char *line);
int first_token(const char *line, char *token, int capacity);
int split_fields(char *line, int count, char **fields, int capacity, int *rest_index);
int parse_uint(const char *token, int *value);
int fixed_fields(char *line, int count, char **fields, int capacity);
const char *status_code(Status status);

void doc_zero(Doc *doc);
int doc_init(Doc *doc, int doc_id, const char *title);
void doc_free(Doc *doc);
int doc_clone(Doc *dst, const Doc *src);
int doc_write_line(Doc *doc, int pos, const char *text);
int doc_delete_line(Doc *doc, int pos);

void workspace_init(Workspace *workspace);
void workspace_free(Workspace *workspace);
Doc *workspace_find(Workspace *workspace, int doc_id);
int workspace_put_clone(Workspace *workspace, const Doc *doc);
int workspace_remove(Workspace *workspace, int doc_id);

void history_init(History *history);
void history_free(History *history);
int history_record(History *history, Workspace *workspace, int doc_id);
int history_undo(History *history, Workspace *workspace, int steps);
int history_depth(const History *history);

Status command_open(Workspace *workspace, History *history, int doc_id, const char *title);
Status command_write(Workspace *workspace, History *history, int doc_id, int pos, const char *text, int *new_count);
Status command_erase(Workspace *workspace, History *history, int doc_id, int pos, int *new_count);
Status command_replace(Workspace *workspace, History *history, int doc_id, int start, int end, const char *needle, const char *replacement, int *replaced);

int count_occurrences(const char *text, const char *needle);
char *replace_all_text(const char *text, const char *needle, const char *replacement, int *count);
SearchResult search_doc(const Doc *doc, const char *needle);

void score_parts(const Doc *doc, int *chars, int *words, int *indent, int *empty);
int score_doc(const Doc *doc);
int rank_docs(const Workspace *workspace, int limit, RankRow *rows, int capacity);

void doc_stats(const Doc *doc, Stats *stats);
void print_stats(const Doc *doc);

void dispatch(Workspace *workspace, History *history, const char *line);
int run_engine(void);

#endif
