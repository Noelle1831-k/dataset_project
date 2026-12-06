#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STORE_CAPACITY 1000
#define HISTORY_LIMIT 250
#define MAX_ID 24
#define MAX_NAME 40
#define MAX_CLASS 16
#define MAX_KIND 16
#define MAX_TOKENS 16
#define MAX_TOKEN 128

typedef struct {
    char fid[MAX_ID + 1];
    char name[MAX_NAME + 1];
    char cls[MAX_CLASS];
    int score;
    int size;
    int flags;
    bool quarantined;
} Rec;

typedef struct {
    Rec items[STORE_CAPACITY];
    int count;
} Store;

typedef struct {
    char kind[MAX_KIND];
    char id[MAX_ID + 1];
    Rec snap;
} Entry;

typedef struct {
    Entry entries[HISTORY_LIMIT];
    int count;
} History;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int count;
} TokenList;

int tokenize_line(const char *line, TokenList *out);
bool parse_int(const char *token, int low, int high, int *out);
bool parse_id(const char *token, char *out);
bool parse_name(const char *token, char *out);
bool parse_class(const char *token, char *out);
bool parse_flags(const char *token, int *out);
int class_weight(const char *cls);
bool arity(const TokenList *tokens, int expected);
bool token_equals_ci(const char *token, const char *upper);
void emit_error(const char *code);

void store_init(Store *st);
int store_find(const Store *st, const char *fid);
bool store_has(const Store *st, const char *fid);
Rec *store_at(Store *st, int idx);
int store_insert(Store *st, const Rec *rec);
bool store_erase(Store *st, const char *fid);
int store_count(const Store *st);
bool store_at_capacity(const Store *st);
int store_copy(const Store *st, Rec *out);
void record_init(Rec *rec, const char *fid, const char *name, int score,
                 int size, const char *cls, int flags);

void history_init(History *hist);
void history_push(History *hist, const Entry *entry);
bool history_pop(History *hist, Entry *entry);
void apply_undo(Store *st, History *hist);

int popcount_bits(int value);
int threat_of(const Rec *rec);
const char *verdict_of(int threat);
const char *action_of(int threat);
void cmd_top(const TokenList *tokens, const Store *st);

void cmd_add(const TokenList *tokens, Store *st, History *hist);
void cmd_update(const TokenList *tokens, Store *st, History *hist);
void cmd_remove(const TokenList *tokens, Store *st, History *hist);
void cmd_quarantine(const TokenList *tokens, Store *st, History *hist);

void cmd_scan(const TokenList *tokens, const Store *st);
void cmd_list(const TokenList *tokens, const Store *st);
void cmd_stats(const TokenList *tokens, const Store *st);

void dispatch(const TokenList *tokens, Store *st, History *hist);

#endif
