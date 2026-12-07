#ifndef COMMON_H
#define COMMON_H
#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MONSTERS 128
#define MAX_SNAPSHOTS 96
#define MAX_TOKENS 20
#define TOKEN_LEN 64
#define MAX_PAIRS 16
#define MAX_LINE 256

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_DUP, ST_RANGE } StatusCode;

typedef struct {
    int64_t id;
    char name[25];
    char element[8];
    int64_t hp;
    int64_t atk;
    int64_t defense;
    int64_t reward;
    int defeated;
} Monster;

typedef struct {
    Monster items[MAX_MONSTERS];
    int count;
    int64_t earned;
} Registry;

typedef struct {
    Monster items[MAX_MONSTERS];
    int count;
    int64_t earned;
} Snapshot;

typedef struct {
    Snapshot snaps[MAX_SNAPSHOTS];
    int count;
} Journal;

typedef struct {
    char key[16];
    char value[32];
} Pair;

typedef struct {
    char verb[16];
    Pair pairs[MAX_PAIRS];
    int count;
} Parsed;

StatusCode lex_decode_int(const char *text, int64_t *out);
int lex_tokenize(char *line, char (*tokens)[TOKEN_LEN], int max_tokens);
StatusCode lex_parse(char *line, Parsed *out);
const char *lex_get(const Parsed *parsed, const char *key);
bool lex_exact(const Parsed *parsed, const char *keys[], int count);
const char *dom_tier(int64_t reward);
StatusCode dom_build(const Parsed *parsed, Monster *out);
void dom_line(const Monster *monster, char *out, size_t cap);

void reg_init(Registry *reg);
Monster *reg_find(Registry *reg, int64_t id);
StatusCode reg_add(Registry *reg, const Monster *monster);
void reg_snapshot(const Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snap);
int reg_defeated(const Registry *reg);

StatusCode ops_register(Registry *reg, const Parsed *parsed);
StatusCode ops_update(Registry *reg, const Parsed *parsed);
StatusCode ops_defeat(Registry *reg, const Parsed *parsed);

void jrn_record(Journal *journal, const Registry *reg);
void jrn_drop(Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t count);

StatusCode srch_filter(const Registry *reg, const Parsed *parsed);
void met_report(const Registry *reg);
#endif
