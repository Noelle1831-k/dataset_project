#ifndef DRIFT_COMMON_H
#define DRIFT_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TOK_MAX 16
#define TOK_LEN 80
#define FIELD_MAX 16
#define FIELD_KEY 32
#define FIELD_VAL 80
#define DRIVER_LEN 17

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char driver[DRIVER_LEN];
    char car[8];
    char grade[8];
    int64_t speed;
    int64_t angle;
    int64_t combo;
    int64_t score;
} Run;

typedef struct {
    char key[FIELD_KEY];
    char value[FIELD_VAL];
} Field;

typedef struct {
    Field items[FIELD_MAX];
    int count;
} FieldSet;

typedef struct {
    char command[TOK_LEN];
    char tokens[TOK_MAX][TOK_LEN];
    int count;
    bool blank;
} InputLine;

typedef struct {
    Run *runs;
    int count;
    int cap;
} Registry;

typedef struct {
    char operation[20];
    Run *state;
    int count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int depth;
    int cap;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    int64_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t best;
    int64_t spread;
    int64_t legends;
} Summary;

bool lex_split(const char *line, InputLine *out);
bool lex_fields(const InputLine *input, FieldSet *fields);
bool lex_exact(const FieldSet *fields, const char *const *wanted, int wanted_count);
const char *lex_field(const FieldSet *fields, const char *key);
bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out);
bool lex_parse_word(const char *raw, char *out, size_t cap);
const char *lex_status(StatusCode status);
bool dom_valid_car(const char *car);
int64_t dom_score(const char *car, int64_t speed, int64_t angle, int64_t combo);
const char *dom_classify(int64_t score, int64_t combo);
bool dom_build(const char *driver, const char *car, int64_t speed, int64_t angle,
               int64_t combo, Run *out);
void reg_init(Registry *reg);
void reg_free(Registry *reg);
Run *reg_find(Registry *reg, const char *driver);
bool reg_put(Registry *reg, const Run *run);
bool reg_drop(Registry *reg, const char *driver);
void reg_restore(Registry *reg, const Run *records, int count);
void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const char *operation, const Registry *reg);
int jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *reg, int steps);
void ops_init(Engine *engine);
void ops_free(Engine *engine);
void ops_register(Engine *engine, const InputLine *input);
void ops_update(Engine *engine, const InputLine *input);
void ops_remove(Engine *engine, const InputLine *input);
void ops_rollback(Engine *engine, const InputLine *input);
int srch_filter(const Run *runs, int count, const char *car, int64_t minimum, Run *out);
int srch_top(const Run *runs, int count, int top, Run *out);
void met_report(const Run *runs, int count);
void met_filter(const Run *runs, int count);
void met_board(const Run *runs, int count);
#endif
