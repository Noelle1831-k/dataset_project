#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 256
#define MAX_TOKENS 8
#define HIST_MAX 32
#define ID_LIMIT 16
#define NAME_LIMIT 60
#define KIND_LIMIT 3
#define AFFIX_LIMIT 12
#define SIZE_LIMIT 10485760LL
#define DUR_LIMIT 86400000LL
#define DATE_FLOOR 19700101LL
#define DATE_CEIL 21001231LL

typedef struct {
    char id[ID_LIMIT + 1];
    char name[NAME_LIMIT + 1];
    char kind[KIND_LIMIT + 1];
    long long dur;
    long long size;
    long long date;
} Media;

typedef struct {
    Media items[MAX_ITEMS];
    int count;
} Snap;

typedef struct {
    Media items[MAX_ITEMS];
    int count;
    Snap frames[HIST_MAX];
    int head;
    int depth;
} Store;

typedef struct {
    char code[64];
} Reject;

typedef struct {
    char id[ID_LIMIT + 1];
    char name[NAME_LIMIT + 1];
} RenameStep;

typedef struct {
    RenameStep steps[MAX_ITEMS];
    int count;
    long long start;
    long long step;
} RenamePlan;

/* parser.c */
int tokenize(char *line, char **out, int max_tokens);
void to_upper(char *text);
bool parse_int(const char *token, long long *out);
bool read_int(const char *token, long long low, long long high, long long *out, Reject *err);
bool valid_word(const char *text, size_t limit);
bool valid_id(const char *text);
bool valid_name(const char *text);
bool valid_kind(const char *text);
bool valid_field(const char *text);
bool check_affix(const char *text, Reject *err);
const char *decode_optional(const char *text);
bool require_arity(int have, int want, Reject *err);
void raise_error(Reject *err, const char *code);

/* store.c */
Media *find_media(Store *st, const char *id);
const char *name_owner(Store *st, const char *name, const char *skip_id);
bool insert_media(Store *st, const Media *rec, Reject *err);
bool remove_media(Store *st, const char *id);
int sorted_items(Store *st, Media **out);
int by_kind(Store *st, const char *kind, Media **out);
int kind_count(Store *st, const char *kind);
bool in_matched(Media **matches, int total, const char *id);

/* history.c */
void capture_snapshot(Store *st, Snap *snap);
void commit_snapshot(Store *st, const Snap *snap);
bool undo_snapshots(Store *st, int count, int *left, Reject *err);

/* mutations.c */
bool build_record(char **args, int n, Media *rec, Reject *err);
bool apply_field(Media *rec, const char *field, const char *token, Reject *err);
bool add_media(Store *st, char **args, int n, Reject *err);
bool update_media(Store *st, char **args, int n, Reject *err);
bool delete_media(Store *st, char **args, int n, Reject *err);
void split_name(const char *name, char *stem, char *ext);
bool plan_rename(Store *st, char **args, int n, RenamePlan *plan, Reject *err);
bool apply_rename(Store *st, char **args, int n, Reject *err);

/* query.c */
bool list_files(Store *st, char **args, int n, Reject *err);

/* ranking.c */
int cmp_ll(long long left, long long right);
bool rank_before(Media *left, Media *right, const char *key);
int rank_pool(Store *st, const char *key, Media **out);
bool rank_list(Store *st, char **args, int n, Reject *err);

/* analytics.c */
bool stats_line(Store *st, Reject *err);

#endif
