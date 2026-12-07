#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVS 64
#define MAX_FILES 64
#define MAX_PATCHES 32
#define MAX_HISTORY 256
#define MAX_TOKENS 16
#define ID_LIMIT 16
#define PATH_LIMIT 48

#define ID_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
#define PATH_CHARS ID_CHARS "/."

typedef struct {
    char did[ID_LIMIT + 1];
    char name[ID_LIMIT + 1];
    int skill;
    long long commits;
    long long lines_changed;
} Dev;

typedef struct {
    int start;
    int end;
    int added;
    int seq;
} Patch;

typedef struct {
    int start;
    int end;
    long long added;
} Cluster;

typedef struct {
    char fid[ID_LIMIT + 1];
    char path[PATH_LIMIT + 1];
    char owner[ID_LIMIT + 1];
    long long lines;
    long long version;
    bool locked;
    char lock[ID_LIMIT + 1];
    Patch patches[MAX_PATCHES];
    int npatch;
} CodeFile;

enum {
    KIND_DEV = 1,
    KIND_FILE = 2,
    KIND_COMMIT = 3
};

typedef struct {
    int kind;
    char key[ID_LIMIT + 1];
    char dev[ID_LIMIT + 1];
    long long prev_lines;
    long long prev_version;
    long long changed;
} HistRec;

typedef struct {
    Dev devs[MAX_DEVS];
    int ndev;
    CodeFile files[MAX_FILES];
    int nfiles;
    long long total_commits;
    HistRec hist[MAX_HISTORY];
    int nhist;
} Store;

/* parser.c */
int tokenize(char *line, char **tokens, int max_tokens);
bool is_int_token(const char *tok);
long long parse_ll(const char *tok);
bool in_range(const char *tok, long long low, long long high, long long *out);
bool valid_text(const char *tok, int limit, const char *allowed);
bool valid_id(const char *tok);
bool valid_path(const char *tok);

/* store.c */
void store_init(Store *store);
Dev *find_dev(Store *store, const char *did);
CodeFile *find_file(Store *store, const char *fid);
bool name_taken(Store *store, const char *name);
bool path_taken(Store *store, const char *path);
int lock_load(Store *store, const char *did);
long long total_lines(Store *store);
long long total_changed(Store *store);
void remove_dev(Store *store, const char *did);
void remove_file(Store *store, const char *fid);

/* mutations.c */
int merge_patches(const Patch *patches, int count, Cluster *out);
void handle_dev(Store *store, char **tokens, int ntok);
void handle_file(Store *store, char **tokens, int ntok);
void handle_open(Store *store, char **tokens, int ntok);
void handle_edit(Store *store, char **tokens, int ntok);
void handle_commit(Store *store, char **tokens, int ntok);

/* history.c */
void record(Store *store, int kind, const char *key, const char *dev,
            long long prev_lines, long long prev_version, long long changed);
void undo(Store *store, char **tokens, int ntok);

/* query.c */
void handle_query(Store *store, char **tokens, int ntok);
void handle_find(Store *store, char **tokens, int ntok);

/* ranking.c */
void handle_review(Store *store, char **tokens, int ntok);
void handle_top(Store *store, char **tokens, int ntok);

/* analytics.c */
long long median_value(long long *values, int count);
void handle_stats(Store *store, char **tokens, int ntok);

/* main.c */
void dispatch(Store *store, char **tokens, int ntok);

#endif
