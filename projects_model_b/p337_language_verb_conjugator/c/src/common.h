#ifndef COMMON_H
#define COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 16
#define LEX_MAX_LINE 512
#define OUT_MAX_LINES 8
#define OUT_LINE_LEN 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char ident[13];
    char lemma[21];
    char lang[3];
    char group[3];
    char stem[21];
    int irregular;
    int64_t score;
    int drills;
    int seq;
} Verb;

typedef struct {
    Verb *items;
    int count;
    int capacity;
    int counter;
} Registry;

typedef struct {
    Verb *items;
    int count;
    int counter;
} RegistrySnapshot;

typedef struct {
    int seq;
    char action[12];
    RegistrySnapshot snap;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    int count;
    int capacity;
    int serial;
} Journal;

typedef struct {
    char command[16];
    char keys[LEX_MAX_TOKENS][16];
    char values[LEX_MAX_TOKENS][64];
    int count;
} Parsed;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_LEN];
    int count;
} Output;

int lex_tokenize(const char *line, Parsed *out);
int lex_require(const Parsed *input, const char *const *names, int count);
const char *lex_value(const Parsed *input, const char *key);
int lex_int(const Parsed *input, const char *key, int low, int high, int *out);
bool lex_valid_id(const char *value);
bool lex_valid_word(const char *value, size_t minimum);
const char *lex_status(StatusCode status);

bool dom_group_valid(const char *lang, const char *group);
const char *dom_mastery(int64_t score);
void dom_make_verb(Verb *out, const char *ident, const char *lemma,
                   const char *lang, const char *group, const char *stem,
                   int irregular);
bool dom_conjugate(const Verb *verb, const char *tense, int person,
                   char *out, size_t size);
int64_t dom_gain(int person, int irregular);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_add(Registry *reg, const Verb *verb);
Verb *reg_find(Registry *reg, const char *ident);
bool reg_remove(Registry *reg, const char *ident);
int reg_count(const Registry *reg);
RegistrySnapshot reg_snapshot(const Registry *reg);
void reg_snapshot_clear(RegistrySnapshot *snap);
void reg_restore(Registry *reg, RegistrySnapshot *snap);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *action, RegistrySnapshot *snap);
bool jrn_rollback(Journal *journal, Registry *reg, Output *out);
void jrn_free(Journal *journal);

void ops_create(Registry *reg, Journal *journal, const Parsed *input, Output *out);
void ops_conjugate(Registry *reg, Journal *journal, const Parsed *input, Output *out);
void ops_update(Registry *reg, Journal *journal, const Parsed *input, Output *out);
void ops_remove(Registry *reg, Journal *journal, const Parsed *input, Output *out);

void srch_handle(Registry *reg, const Parsed *input, Output *out);
void met_report(Registry *reg, Journal *journal, Output *out);

void out_error(Output *out, StatusCode status);
void out_line(Output *out, const char *line);

#endif
