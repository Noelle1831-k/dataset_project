#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RACE_COUNT 4
#define CLASS_COUNT 4
#define ATTR_COUNT 5
#define MAX_TOKENS 8
#define TOKEN_LEN 64

extern const char *RACE_LIST[RACE_COUNT];
extern const char *CLASS_LIST[CLASS_COUNT];
extern const char *ATTR_LIST[ATTR_COUNT];

struct Character {
    char cid[32];
    char name[32];
    char race[16];
    char klass[16];
    int level;
    int strv;
    int dexv;
    int intv;
    int vitv;
    char equipped[4][16];
    int eqcount;
};
typedef struct Character Character;

struct Store {
    long long points;
    long long total_created;
    long long total_deleted;
    Character **items;
    int count;
    int cap;
};
typedef struct Store Store;

struct Frame {
    char op[16];
    char cid[32];
    char attr[16];
    char item[16];
    int prev;
    int count;
    int pos;
    int has_snap;
    Character snap;
};
typedef struct Frame Frame;

struct History {
    Frame *frames;
    int count;
    int cap;
};
typedef struct History History;

int split_line(const char *line, char tokens[MAX_TOKENS][TOKEN_LEN]);
int is_int_tok(const char *tok);
long long to_int_tok(const char *tok);
int is_word_tok(const char *tok, int maxlen);
int in_range_ll(long long value, long long low, long long high);
int race_index(const char *value);
int class_index(const char *value);
int attr_index(const char *value);
int *attr_slot(Character *ch, int index);

Character *make_character(Character *ch, const char *cid, const char *name,
                          const char *race, const char *klass);
void store_reset(Store *store, long long budget);
Character *store_lookup(Store *store, const char *cid);
int store_index_of(Store *store, const char *cid);
int store_add(Store *store, const Character *ch);
int store_remove_at(Store *store, int pos, Character *out);
int store_insert_at(Store *store, int pos, const Character *ch);
void store_free(Store *store);

void hist_clear(History *hist);
int hist_push(History *hist, const Frame *frame);
int hist_empty(const History *hist);
int hist_undo(History *hist, Store *store, char *op_out, int op_len);
void hist_free(History *hist);

void cmd_init(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
              int ntokens);
void cmd_create(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
                int ntokens);
void cmd_set(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
             int ntokens);
void cmd_equip(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
               int ntokens);
void cmd_levelup(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
                 int ntokens);
void cmd_del(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
             int ntokens);

void cmd_get(Store *store, char tokens[MAX_TOKENS][TOKEN_LEN], int ntokens);
void cmd_list(Store *store, char tokens[MAX_TOKENS][TOKEN_LEN], int ntokens);
int char_matches(const Character *ch, const char *race, const char *klass);

int rank_less(const Character *a, const Character *b);
void cmd_top(Store *store, char tokens[MAX_TOKENS][TOKEN_LEN], int ntokens);

int attr_mod(int value);
long long char_score(const Character *ch);
long long char_power(const Character *ch);
long long spent_points(const Character *ch);
long long floor_div(long long num, long long den);
void cmd_stats(Store *store);

int dispatch(Store *store, History *hist,
             char tokens[MAX_TOKENS][TOKEN_LEN], int ntokens);

#endif
