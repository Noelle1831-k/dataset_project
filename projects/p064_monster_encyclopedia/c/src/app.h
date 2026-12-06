#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define CAPACITY 200
#define MAX_HISTORY 64
#define MON_NAME_MAX 31
#define FAMILY_MAX 15
#define WEAK_MAX 15
#define LINE_MAX_LEN 1024
#define MAX_TOKENS 24
#define MAX_TOKEN_LEN 96
#define OUT_MAX 24000

typedef enum {
    RC_OK = 0,
    RC_ARG,
    RC_DOMAIN,
    RC_DUP,
    RC_NOENT,
    RC_FULL,
    RC_FIELD,
    RC_ALREADY,
    RC_UNDO,
    RC_CMD
} ResultCode;

typedef struct {
    int mid;
    char name[MON_NAME_MAX + 1];
    char family[FAMILY_MAX + 1];
    int tier;
    int hp;
    int atk;
    int dfn;
    int reward;
    char weakness[WEAK_MAX + 1];
    int defeated;
} Monster;

typedef struct {
    char op[8];
    int mid;
    char field[16];
    char old_value[MAX_TOKEN_LEN];
    int reward;
} HistoryEntry;

typedef struct {
    Monster items[CAPACITY];
    int count;
    int positions[10000];
    long long total_reward;
    int defeats;
    int version;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
} Store;

int tokenize_line(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens);
int parse_uint(const char *token, int *out);
int is_word(const char *token, int limit);
int is_field(const char *name);
int is_sort_mode(const char *mode);
void field_bounds(const char *field, int *low, int *high);
int field_word_limit(const char *field);
void to_upper(char *text);
void copy_token(char *dst, size_t cap, const char *src);
const char *code_name(ResultCode code);
void buf_reset(char *buf);
void buf_append(char *buf, const char *fmt, ...);

void store_init(Store *state);
int threat_score(const Monster *mon);
Monster *store_find(Store *state, int mid);
int store_insert(Store *state, const Monster *mon);
int store_remove(Store *state, int mid);
int store_full(const Store *state);
int store_count(const Store *state);

ResultCode add_monster(Store *state, char (*args)[MAX_TOKEN_LEN], int argc,
                       char *out, HistoryEntry *entry);
ResultCode update_monster(Store *state, char (*args)[MAX_TOKEN_LEN], int argc,
                          char *out, HistoryEntry *entry);
ResultCode defeat_monster(Store *state, char (*args)[MAX_TOKEN_LEN], int argc,
                          char *out, HistoryEntry *entry);

void history_init(Store *state);
void history_record(Store *state, const HistoryEntry *entry, int has_entry);
ResultCode history_undo(Store *state, char *out);

ResultCode query_detail(Store *state, char (*args)[MAX_TOKEN_LEN], int argc, char *out);
ResultCode query_search(Store *state, char (*args)[MAX_TOKEN_LEN], int argc, char *out);

int rank_less(const Monster *left, const Monster *right, const char *mode);
int rank_order(Monster **rows, int count, const char *mode, Monster **out);
int rank_top(Monster **rows, int count, const char *mode, int limit, Monster **out);

ResultCode analytics_stats(Store *state, char (*args)[MAX_TOKEN_LEN], int argc, char *out);

#endif
