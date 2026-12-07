#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_TAGS 8
#define MAX_TOKENS 128
#define MAX_LINE 4096
#define MAX_MSG 201
#define MAX_SLUG 33
#define MAX_TAG_LEN 17
#define MAX_SEV 8
#define UNDO_CAP 64
#define HISTORY_CAP 500
#define MAX_TS 4102444800LL

typedef struct Record {
    int id;
    char project[MAX_SLUG];
    char module[MAX_SLUG];
    char sev[MAX_SEV];
    long long ts;
    char msg[MAX_MSG];
    char status[16];
    int ntags;
    char tags[MAX_TAGS][MAX_TAG_LEN];
} Record;

typedef struct Store {
    Record items[MAX_RECORDS];
    int count;
} Store;

typedef struct Inverse {
    char op[16];
    int id;
    char sev[MAX_SEV];
    long long ts;
    char msg[MAX_MSG];
    char tag[MAX_TAG_LEN];
    char status[16];
    Record rec;
    int has_rec;
} Inverse;

typedef struct Outcome {
    char err[16];
    char action[16];
    int id;
    int has_inverse;
    Inverse inv;
    char reply[80];
} Outcome;

typedef struct Entry {
    int seq;
    char action[16];
    int id;
} Entry;

typedef struct History {
    Inverse stack[UNDO_CAP];
    int depth;
    Entry entries[HISTORY_CAP];
    int nentries;
    int seq;
} History;

int split_tokens(char *line, char **tokens, int max_tokens);
int is_digits(const char *text);
int parse_int_token(const char *token, long long *out);
int parse_pos_id(const char *token, int *out);
int valid_slug(const char *token, int maxlen);
int severity_weight(const char *token);
const char *severity_name(int weight);
int parse_message(char **tokens, int ntokens, int start, char *out, int out_size);
int valid_status(const char *token);
int valid_tag(const char *token);

void store_init(Store *store);
int store_find(const Store *store, int id);
Record *store_get(Store *store, int id);
int store_has(const Store *store, int id);
int store_is_full(const Store *store);
void store_put(Store *store, const Record *rec);
int store_drop(Store *store, int id, Record *out);
int store_ids(const Store *store, int *out);
int store_filter_ids(const Store *store, const char *project, const char *sev,
                     const char *status, const char *tag, int *out);

Outcome mut_add(Store *store, char **tokens, int ntokens);
Outcome mut_update(Store *store, char **tokens, int ntokens);
Outcome mut_tag(Store *store, char **tokens, int ntokens);
Outcome mut_untag(Store *store, char **tokens, int ntokens);
Outcome mut_resolve(Store *store, char **tokens, int ntokens);
Outcome mut_reopen(Store *store, char **tokens, int ntokens);
Outcome mut_del(Store *store, char **tokens, int ntokens);

void history_init(History *hist);
void history_push(History *hist, const char *action, int id, const Inverse *inv);
int history_depth(const History *hist);
int history_record(Store *store, int rid, const char *tag, int add_mode);
int apply_inverse(Store *store, const Inverse *inv);
void cmd_undo(Store *store, History *hist, char **tokens, int ntokens);
void cmd_history(const History *hist, char **tokens, int ntokens);
void cmd_depth(const History *hist);

void cmd_get(Store *store, char **tokens, int ntokens);
void cmd_query(Store *store, char **tokens, int ntokens);
int match_record(const Record *rec, const char *project, const char *sev,
                 const char *status);
int scan_open(Store *store, const char *project, int *out);

int record_score(const Record *rec);
int better_record(const Record *left, const Record *right);
void sort_records(Record *pool, int n);
const Record *best_record(const Record *pool, int n);
void cmd_rank(Store *store, char **tokens, int ntokens);

int gather(const Store *store, const char *project, Record *out);
long long median_weight(const long long *weights, int n);
void cmd_stats(Store *store, char **tokens, int ntokens);

void dispatch(Store *store, History *hist, char **tokens, int ntokens);
void run_stream(FILE *input);

#endif
