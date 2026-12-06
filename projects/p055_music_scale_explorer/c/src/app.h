#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOKEN_LEN 64
#define MAX_TOKENS 10
#define SCALE_CAPACITY 64
#define HISTORY_CAPACITY 256
#define DEGREE_CAPACITY 16

typedef struct {
  char id[16];
  char name[24];
  int root;
  int degrees[DEGREE_CAPACITY];
  int deg_count;
  long long plays;
  long long rev;
} Scale;

typedef struct {
  int kind;
  char id[16];
  int delta;
  Scale snapshot;
  int has_snapshot;
} Record;

typedef struct {
  Scale slots[SCALE_CAPACITY];
  int count;
} Store;

typedef struct {
  Record records[HISTORY_CAPACITY];
  int count;
} History;

typedef struct {
  int ok;
  char text[256];
  Record record;
} Outcome;

void copy_text(char *dst, size_t cap, const char *src);
int tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
int parse_int_token(const char *tok, long long *out);
int is_ident(const char *tok, int max_len);
int parse_degrees_token(const char *tok, int *out, int *count);
int check_degrees(const int *values, int count);

void scale_init(Scale *scale, const char *id, const char *name, int root, const int *degrees, int deg_count);
int scale_span(const Scale *scale);
int scale_note_at(const Scale *scale, int index);

void store_init(Store *store);
int store_find(const Scale *slots, int count, const char *id);
Scale *store_get(Store *store, const char *id);
int store_insert(Store *store, const Scale *scale);
int store_remove(Store *store, const char *id, Scale *gone);
int store_restore(Store *store, const Scale *scale);

Outcome outcome_error(const char *code);
Outcome mutation_add(Store *store, const char *id, const char *name, int root, const int *degrees, int deg_count);
Outcome mutation_del(Store *store, const char *id);
Outcome mutation_transpose(Store *store, const char *id, int delta);
Outcome mutation_play(Store *store, const char *id, int n);

void history_init(History *history);
int history_push(History *history, const Record *record);
int history_pop(History *history, Record *out);
int history_undo(History *history, Store *store, int steps);

void list_scales(const Store *store, int low, int high);
void top_k(const Store *store, int k);
void print_stats(const Store *store);

#endif
