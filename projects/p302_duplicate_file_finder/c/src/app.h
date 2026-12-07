#ifndef DUPLICATE_FINDER_APP_H
#define DUPLICATE_FINDER_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STORE_CAP 4096
#define HISTORY_CAP 4096
#define FIELD_CAP 64
#define KEY_CAP 128

#define MAX_ID 1000000000LL
#define MAX_SIZE 1000000000LL

#define HIST_ADD 1
#define HIST_UPDATE 2
#define HIST_DELETE 3

typedef struct {
    int id;
    long long size;
    char name[FIELD_CAP];
    char hash[FIELD_CAP];
    char dir[FIELD_CAP];
} FileItem;

typedef struct {
    int kind;
    FileItem record;
} HistoryAction;

typedef struct {
    char key[KEY_CAP];
    long long total;
    long long largest;
    long long wasted;
    int *ids;
    size_t count;
    size_t ids_cap;
} DuplicateGroup;

typedef struct {
    FileItem files[STORE_CAP];
    size_t count;
} FileStore;

typedef struct {
    HistoryAction actions[HISTORY_CAP];
    size_t count;
} History;

size_t tokenize(char *line, char **tokens, size_t max_tokens);
bool parse_long(const char *text, long long *value);
bool parse_id(const char *text, int *value);
bool parse_size(const char *text, long long *value);
bool parse_record(char **args, size_t argc, FileItem *record);
bool valid_kind(const char *kind);

void store_init(FileStore *store);
FileItem *store_find(FileStore *store, int id);
bool store_insert(FileStore *store, const FileItem *record);
bool store_remove(FileStore *store, int id, FileItem *removed);
bool store_replace(FileStore *store, const FileItem *record);

void history_init(History *history);
bool history_record(History *history, int kind, const FileItem *item);
bool history_undo(History *history, FileStore *store, int *kind, int *id);

void add_file(FileStore *store, History *history, char **args, size_t argc, char *out, size_t cap);
void update_file(FileStore *store, History *history, char **args, size_t argc, char *out, size_t cap);
void delete_file(FileStore *store, History *history, char **args, size_t argc, char *out, size_t cap);

void sort_files(FileItem *files, size_t count);
void print_list(FileStore *store, long long minimum, long long maximum);
size_t group_duplicates(const FileItem *files, size_t count, const char *kind, DuplicateGroup *groups, size_t capacity);
void print_duplicates(const FileItem *files, size_t count, const char *kind);
long long integer_median(long long *values, size_t count);
void print_stats(FileStore *store);

#endif
