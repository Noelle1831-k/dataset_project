#ifndef QUICKBITE_COMMON_H
#define QUICKBITE_COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define TOKEN_ID_CAP 17
#define TOKEN_NAME_CAP 21
#define TOKEN_MODE_CAP 9
#define PAIR_KEY_CAP 25
#define PAIR_VALUE_CAP 513
#define OUTPUT_LINE_CAP 320
#define OUTPUT_MAX_LINES 50
#define MAX_PLAN_ITEMS 12

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_DUP_ID,
    ST_NOT_FOUND,
    ST_EMPTY_JOURNAL,
    ST_BUDGET,
    ST_NO_MATCH,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char key[PAIR_KEY_CAP];
    char value[PAIR_VALUE_CAP];
} Pair;

typedef struct {
    char lines[OUTPUT_MAX_LINES][OUTPUT_LINE_CAP];
    int count;
} Output;

typedef struct {
    char id[TOKEN_ID_CAP];
    char restaurant[TOKEN_NAME_CAP];
    int64_t price;
    int64_t rating;
    int64_t prep;
    char cuisine[TOKEN_NAME_CAP];
    char diet[TOKEN_NAME_CAP];
    int active;
} Dish;

typedef struct {
    char user[TOKEN_ID_CAP];
    char items[MAX_PLAN_ITEMS][TOKEN_ID_CAP];
    int item_count;
    int64_t spend;
    int64_t fee;
    int64_t total;
    int64_t value;
    char mode[TOKEN_MODE_CAP];
} Plan;

typedef struct {
    Dish *rows;
    size_t count;
    size_t cap;
} DishVec;

typedef struct {
    Plan *rows;
    size_t count;
    size_t cap;
} PlanVec;

typedef struct Snapshot {
    Dish *dishes;
    size_t dish_count;
    Plan *plans;
    size_t plan_count;
} Snapshot;

typedef struct {
    DishVec dishes;
    PlanVec plans;
    int64_t commands;
    int64_t mutations;
} Registry;

typedef struct {
    Snapshot *items;
    size_t size;
    size_t cap;
    int64_t rollbacks;
} Journal;

typedef enum { SORT_VALUE = 0, SORT_RATING, SORT_PRICE, SORT_PREP, SORT_ID } SortKind;

typedef struct {
    int64_t max_price;
    int64_t min_rating;
    int active;
    int has_cuisine;
    int has_diet;
    char cuisine[TOKEN_NAME_CAP];
    char diet[TOKEN_NAME_CAP];
    SortKind sort_kind;
    int descending;
} FilterSpec;

int lex_blank(const char *raw);
int lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_decode_token(const char *text, int low, int high, char *out, size_t cap);
int lex_parse_line(const char *raw, char *command, size_t cap, Pair *pairs, int *pair_count);
int lex_only_keys(const Pair *pairs, int count, const char *const *allowed, int allowed_count);
int lex_require_keys(const Pair *pairs, int count, const char *const *required, int required_count);

int64_t dom_value(const Dish *dish);
int dom_build_dish(const Pair *pairs, int count, Dish *out);
int dom_is_premium(const Dish *dish);

int reg_add(Registry *reg, const Dish *dish);
Dish *reg_find(Registry *reg, const char *id);
int reg_remove(Registry *reg, const char *id);
int reg_set_plan(Registry *reg, const Plan *plan);
size_t reg_dish_count(const Registry *reg);
size_t reg_plan_count(const Registry *reg);
void reg_note_command(Registry *reg);
void reg_note_mutation(Registry *reg);
int reg_capture(const Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snapshot);
void reg_free(Registry *reg);

int jrn_record(Journal *journal, Snapshot *snapshot);
size_t jrn_size(const Journal *journal);
size_t jrn_rollback(Journal *journal, Registry *reg, size_t steps);
int64_t jrn_rollbacks(const Journal *journal);
void jrn_free(Journal *journal);

void out_add(Output *out, const char *format, ...);
void met_report(const Registry *reg, const Journal *journal, Output *out);

int srch_filter(Registry *reg, const FilterSpec *spec, DishVec *out);
int srch_plan(Registry *reg, int64_t budget, int64_t count, int has_cuisine,
              const char *cuisine, int has_diet, const char *diet, int64_t fee,
              DishVec *out, int64_t *spend, int64_t *value);
void srch_free(DishVec *vec);

StatusCode ops_dispatch(Registry *reg, Journal *journal, const char *command,
                        const Pair *pairs, int count, Output *out);
const char *status_name(StatusCode status);

#endif
