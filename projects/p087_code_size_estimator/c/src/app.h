#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 200
#define MAX_ID_LEN 24
#define MAX_LABEL_LEN 16
#define MAX_HISTORY 512
#define MAX_TOKENS 16
#define LINE_SIZE 512

typedef struct {
    char id[MAX_ID_LEN + 1];
    char lang[8];
    char kind[8];
    int loc;
    int blank;
    int comment;
    int cplx;
} FileEntry;

typedef struct {
    int count;
    FileEntry items[MAX_FILES];
} Snapshot;

typedef struct {
    char label[MAX_LABEL_LEN];
    Snapshot before;
    Snapshot after;
} Frame;

typedef struct {
    Frame frames[MAX_HISTORY];
    int len;
    int pos;
    char last[MAX_LABEL_LEN];
    bool batch_active;
    Snapshot batch_before;
    int batch_ops;
} History;

typedef struct {
    FileEntry items[MAX_FILES];
    int count;
    int revision;
} Store;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char lang[8];
    char kind[8];
    int loc;
    int blank;
    int comment;
    int cplx;
} AddArgs;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char field[16];
    char text[32];
    int number;
    bool numeric;
} SetArgs;

typedef struct {
    char lang[8];
    char kind[8];
} FilterArgs;

typedef struct {
    int k;
    char metric[16];
} RankArgs;

typedef struct {
    int files;
    int loc;
    int code;
    int blank;
    int comment;
    int cplx;
    int mean;
    int median;
    int maximum;
    int outliers;
} Summary;

void copy_text(char *dst, size_t cap, const char *src);
int split_line(char *line, char *tokens[], int capacity);
bool token_ok(const char *value);
const char *read_int(const char *token, int low, int high, int *out);
const char *parse_add(char *parts[], int count, AddArgs *out);
const char *parse_set(char *parts[], int count, SetArgs *out);
const char *parse_filter(char *parts[], int count, FilterArgs *out);
const char *parse_rank(char *parts[], int count, RankArgs *out);
const char *parse_count(char *parts[], int count, int *out);
const char *parse_batch(char *parts[], int count, char *action, size_t cap);

FileEntry make_entry(const char *fid, const char *lang, const char *kind,
                     int loc, int blank, int comment, int cplx);
int code_lines(const FileEntry *entry);
bool valid_entry(const FileEntry *entry);

void store_init(Store *store);
int store_size(const Store *store);
int store_find(const Store *store, const char *fid);
bool store_has(const Store *store, const char *fid);
FileEntry *store_get(Store *store, const char *fid);
bool store_put(Store *store, const FileEntry *entry);
bool store_remove(Store *store, const char *fid);
void store_snapshot(const Store *store, Snapshot *snap);
void store_restore(Store *store, const Snapshot *snap);

const char *apply_add(Store *store, char *parts[], int count);
const char *apply_set(Store *store, char *parts[], int count);
const char *apply_del(Store *store, char *parts[], int count);

bool entry_matches(const FileEntry *entry, const char *lang, const char *kind);
int query_collect(const Store *store, const char *lang, const char *kind,
                  FileEntry *out, int capacity);

History *history_create(void);
void history_free(History *history);
void history_record(History *history, const char *label,
                    const Snapshot *before, const Snapshot *after);
bool history_begin(History *history, const Store *store);
void history_note_batch(History *history);
int history_commit(History *history, const Store *store);
int history_rollback(History *history, Store *store);
int history_undo(History *history, Store *store, int count);
int history_redo(History *history, Store *store, int count);

int metric_value(const FileEntry *entry, const char *metric);
int rank_entries(const Store *store, int k, const char *metric,
                 FileEntry *out, int capacity);
void format_rank(const FileEntry *entries, int count, const char *metric,
                 char *buffer, size_t cap);
void compute_stats(const FileEntry *entries, int count, Summary *out);
void format_stats(const Summary *summary, char *buffer, size_t cap);

#endif
