#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TEXT 32
#define MAX_IDENT 24
#define MAX_PHRASES 4096
#define JOURNAL_LIMIT 64
#define MASTERED_AT 80
#define MASTERY_MAX 100
#define MASTERY_MIN 0
#define QUIZ_LIMIT 50
#define TOKEN_MAX 96
#define MAX_TOKENS 10
#define CAT_COUNT 6
#define GOAL_COUNT 4
#define FIELD_COUNT 4
#define LINE_MAX_CHARS 4096

extern const char *const CATEGORIES[CAT_COUNT];
extern const char *const GOALS[GOAL_COUNT];
extern const char *const FIELDS[FIELD_COUNT];

typedef struct Record {
    char id[MAX_IDENT + 1];
    char cat[16];
    int level;
    char text[MAX_TEXT + 1];
    int mastery;
} Record;

typedef struct Image {
    int present;
    Record rec;
} Image;

typedef struct Entry {
    char id[MAX_IDENT + 1];
    char op[8];
    Image image;
} Entry;

typedef struct Journal {
    Entry entries[JOURNAL_LIMIT];
    int count;
} Journal;

typedef struct Store {
    Record *items[MAX_PHRASES];
    int count;
    long long attempts;
} Store;

bool is_digit_char(char ch);
bool is_alpha_char(char ch);
bool is_ident(const char *tok);
bool is_text_token(const char *tok);
bool parse_int_token(const char *tok, int *value);
bool parse_level(const char *tok, int *value);
bool parse_mastery(const char *tok, int *value);
int category_index(const char *tok);
int goal_index(const char *tok);
int field_index(const char *tok);
int tokenize(const char *line, char (*out)[TOKEN_MAX], int max_tokens);

void make_record(Record *rec, const char *id, const char *cat, int level,
                 const char *text, int mastery);
int record_cost(const Record *rec);
void print_record(const Record *rec);
void store_init(Store *store);
int store_size(const Store *store);
int store_find(const Store *store, const char *id);
Record *store_get(Store *store, const char *id);
bool store_put(Store *store, const Record *rec);
bool store_drop(Store *store, const char *id);
void image_of(const Record *rec, Image *image);
void restore_image(Store *store, const char *id, const Image *image);

void journal_push(Journal *journal, const char *id, const char *op, const Image *image);
void undo_command(Store *store, Journal *journal);

void do_add(Store *store, Journal *journal, char (*args)[TOKEN_MAX], int nargs);
void do_upd(Store *store, Journal *journal, char (*args)[TOKEN_MAX], int nargs);
void do_del(Store *store, Journal *journal, char (*args)[TOKEN_MAX], int nargs);
void do_quiz(Store *store, Journal *journal, char (*args)[TOKEN_MAX], int nargs);

void do_list(Store *store, char (*args)[TOKEN_MAX], int nargs);
int select_count(Store *store, int cat, int lo, int hi);

int goal_score(const Record *rec, int goal);
int ordered_indices(Store *store, int goal, int *out, int cap);
void do_rank(Store *store, char (*args)[TOKEN_MAX], int nargs);
void do_plan(Store *store, char (*args)[TOKEN_MAX], int nargs);

int lower_median(int *values, int total);
const char *progress_band(int mastery);
void do_stats(Store *store, char (*args)[TOKEN_MAX], int nargs);

void dispatch(Store *store, Journal *journal, char (*tokens)[TOKEN_MAX], int ntok);
int run_stream(void);

#endif
