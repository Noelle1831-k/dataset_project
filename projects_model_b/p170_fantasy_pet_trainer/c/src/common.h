#ifndef TRAINER_COMMON_H
#define TRAINER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKENS 16
#define TOKEN_CAP 64
#define ID_CAP 17
#define MAX_STAT 10000
#define MAX_TRAIN 1000
#define MILESTONE 9000
#define REGISTRY_CAP 256
#define HISTORY_CAP 512
#define OUTPUT_CAP 8192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[ID_CAP];
    int species;
    int64_t power;
    int64_t speed;
    int64_t bond;
} Pet;

typedef struct {
    Pet pets[REGISTRY_CAP];
    int count;
} Registry;

typedef struct {
    Registry snapshots[HISTORY_CAP];
    int count;
} Journal;

typedef struct {
    char tokens[MAX_TOKENS][TOKEN_CAP];
    int count;
} ParsedLine;

typedef struct {
    Registry *registry;
    Journal *journal;
} Ops;

bool lex_parse_line(const char *line, ParsedLine *out);
bool lex_i64(const char *raw, int64_t *value);
void lex_upper(char *token);
bool lex_valid_id(const char *raw);

int dom_species(const char *raw);
int dom_skill(const char *raw);
const char *dom_skill_name(int code);
int64_t dom_clamp(int64_t value);
int64_t dom_total(const Pet *pet);
int64_t dom_skill_value(const Pet *pet, int code);
void dom_with_skill(const Pet *pet, int code, int64_t value, Pet *out);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
Pet *reg_find(Registry *reg, const char *id);
bool reg_add(Registry *reg, const Pet *pet);
bool reg_replace(Registry *reg, const Pet *pet);
bool reg_remove(Registry *reg, const char *id);
int64_t reg_total_sum(const Registry *reg);
void reg_snapshot(const Registry *reg, Registry *out);
void reg_restore(Registry *reg, const Registry *snapshot);

void jrn_init(Journal *journal);
int jrn_depth(const Journal *journal);
void jrn_record(Journal *journal, const Registry *reg);
bool jrn_can_rollback(const Journal *journal, int steps);
bool jrn_rollback(Journal *journal, Registry *reg, int steps);

void ops_init(Ops *ops, Registry *reg, Journal *journal);
void ops_register(Ops *ops, const ParsedLine *line, char *out);
void ops_train(Ops *ops, const ParsedLine *line, char *out);
void ops_remove(Ops *ops, const ParsedLine *line, char *out);
void ops_rollback(Ops *ops, const ParsedLine *line, char *out);

int64_t srch_stat_value(const Pet *pet, int stat);
int srch_rank_compare(const void *left, const void *right);
void srch_filter(const Registry *reg, const ParsedLine *line, char *out);
void srch_leaderboard(const Registry *reg, const ParsedLine *line, char *out);

void met_report(const Registry *reg, char *out);

#endif
