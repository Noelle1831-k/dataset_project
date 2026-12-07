#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLASSES 64
#define MAX_PARTY 12
#define MAX_HISTORY 64
#define MAX_TOKENS 24
#define CID_LEN 17
#define NAME_LEN 25

typedef struct {
    char cid[CID_LEN];
    char name[NAME_LEN];
    char role[8];
    int atk;
    int dfn;
    int util;
    int cost;
} ClassItem;

typedef struct {
    int kind;
    char cid[CID_LEN];
    int index;
    int atk;
    int dfn;
    int util;
    int cost;
} HistoryRec;

typedef struct {
    int cap;
    ClassItem classes[MAX_CLASSES];
    int class_count;
    char party[MAX_PARTY][CID_LEN];
    int party_size;
    HistoryRec history[MAX_HISTORY];
    int history_count;
} Store;

int split_line(char *line, char *tokens[], int max_tokens);
bool parse_int_arg(const char *text, int *out);
bool valid_token(const char *text, size_t limit);
const char *canonical_role(const char *text);
int role_bonus(const char *role);

void store_init(Store *store, int cap);
void store_reset(Store *store, int cap);
void store_copy_text(char *dest, size_t size, const char *src);
ClassItem *store_find(Store *store, const char *cid);
int store_party_index(Store *store, const char *cid);
bool store_add_class(Store *store, const ClassItem *item);
bool store_insert_party(Store *store, const char *cid, int index);

void mutation_add(Store *store, char *args[], int count);
void mutation_update(Store *store, char *args[], int count);
void mutation_pick(Store *store, char *args[], int count);
void mutation_drop(Store *store, char *args[], int count);

void history_push_pick(Store *store, const char *cid);
void history_push_drop(Store *store, const char *cid, int index);
void history_push_update(Store *store, const ClassItem *item);
void history_undo(Store *store);

int class_score(const ClassItem *item);
void sorted_classes(Store *store, ClassItem *out[], int *count);
void ranking_top(Store *store, int k);

int select_by_role(ClassItem *items[], int count, const char *role, ClassItem *out[]);
void format_class(const ClassItem *item, char *buffer, size_t size);
void query_role(Store *store, const char *role);

const char *verdict_for(int score);
void analytics_eval(Store *store);
void analytics_stats(Store *store);

void run_stream(Store *store, FILE *source);

#endif
