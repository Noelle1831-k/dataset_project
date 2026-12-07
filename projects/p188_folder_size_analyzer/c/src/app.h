#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FOLDERS 512
#define MAX_HISTORY 64
#define MAX_DEPTH 1024
#define INT_LIMIT 2000000000LL
#define MAX_TOKENS 16
#define TOKEN_LEN 256
#define PATH_BUF 70000

typedef struct Folder {
    int id;
    int parent;
    char name[65];
    long long size;
    long long files;
} Folder;

typedef struct HistoryEntry {
    int kind;
    int id;
    long long size;
    long long files;
    int id_count;
    int ids[4];
    Folder *records;
    int record_count;
} HistoryEntry;

typedef struct State {
    Folder folders[MAX_FOLDERS];
    int count;
    HistoryEntry history[MAX_HISTORY];
    int hist_count;
} State;

typedef struct RangeRow {
    int id;
    char *path;
    long long size;
    long long files;
} RangeRow;

typedef struct RankRow {
    int id;
    char *path;
    long long total;
    long long files;
} RankRow;

typedef struct StatReport {
    int id;
    char *path;
    long long own;
    long long files;
    long long total;
    long long total_files;
    int depth;
    int children;
    int descendants;
} StatReport;

typedef struct Aggregate {
    long long count;
    long long total;
    long long mean;
    long long median;
    long long largest;
    long long smallest;
    long long outliers;
} Aggregate;

int tokenize_line(char *line, char tokens[][TOKEN_LEN], int max_tokens);
int parse_int(const char *text, long long *value);
int parse_nonneg(const char *text, long long *value);
int parse_id(const char *text, int *value);
int parse_parent(const char *text, int *value);
int valid_name(const char *text);
void command_of(char tokens[][TOKEN_LEN], int count, char *out);

void state_init(State *st);
void state_free(State *st);
Folder *find_folder(State *st, int fid);
void folder_path(State *st, const Folder *folder, char *out);
int folder_depth(State *st, const Folder *folder);
Folder *path_exists(State *st, const char *path);
int child_count(State *st, int fid);
int descendant_rows(State *st, int fid, Folder *rows);
int insert_folder(State *st, const Folder *folder);
int remove_folder(State *st, int fid);
char *dup_text(const char *text);

void cmd_add(State *st, char args[][TOKEN_LEN], int argc);
void cmd_update(State *st, char args[][TOKEN_LEN], int argc);
void cmd_delete(State *st, char args[][TOKEN_LEN], int argc);

void record_entry(State *st, const HistoryEntry *entry);
void cmd_undo(State *st);

int build_range_rows(State *st, long long low, long long high, RangeRow *rows);
void free_range_rows(RangeRow *rows, int count);
int stat_report(State *st, int fid, StatReport *out);

void subtree_total(State *st, int fid, long long *tsize, long long *tfiles);
int build_ranked(State *st, RankRow *rows);
void free_ranked_rows(RankRow *rows, int count);

void summarize(State *st, Aggregate *agg);
void print_aggregate(State *st);

void cmd_stat(State *st, char args[][TOKEN_LEN], int argc);
void cmd_top(State *st, char args[][TOKEN_LEN], int argc);
void cmd_range(State *st, char args[][TOKEN_LEN], int argc);
void dispatch(State *st, char tokens[][TOKEN_LEN], int count);

#endif
