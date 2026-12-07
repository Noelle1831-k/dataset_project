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
#define MIN_SEVERITY 0
#define MAX_SEVERITY 100
#define DAY_MIN 1
#define DAY_MAX 366
#define FIELD_MAX 16
#define TOKEN_MAX 16
#define JOURNAL_STEPS_MAX 100
#define LEADERBOARD_MAX 10
typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef struct { char rid[FIELD_MAX + 1]; char symptom[FIELD_MAX + 1]; int64_t severity; int64_t day; int64_t revisions; } Record;
typedef struct { Record *items; int count; int capacity; } Registry;
typedef struct { int kind; char rid[FIELD_MAX + 1]; int has_before; Record before; } JournalEntry;
typedef struct { JournalEntry *items; int count; int capacity; } Journal;
typedef struct { Registry *reg; Journal *jrn; } Operations;
int lex_split(char *line, char **tokens, int maximum);
int lex_command(const char *text, char *out);
int lex_id(const char *text, char *out);
int lex_word(const char *text, char *out);
int lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
Record dom_clone(const Record *record);
int dom_valid(const Record *record);
int dom_adjust(Record *record, int64_t severity);
void reg_init(Registry *reg);
void reg_free(Registry *reg);
int reg_count(const Registry *reg);
Record *reg_get(const Registry *reg, const char *rid);
int reg_add(Registry *reg, const Record *record);
int reg_remove(Registry *reg, const char *rid);
int reg_replace(Registry *reg, const Record *record);
void jrn_init(Journal *jrn);
void jrn_free(Journal *jrn);
void jrn_record(Journal *jrn, int kind, const char *rid, const Record *before);
int64_t jrn_undo(Journal *jrn, Registry *reg, int64_t steps);
void ops_log(Operations *ops, char **args, int count);
void ops_update(Operations *ops, char **args, int count);
void ops_remove(Operations *ops, char **args, int count);
void ops_inspect(Operations *ops, char **args, int count);
void ops_rollback(Operations *ops, char **args, int count);
void srch_filter(Registry *reg, const char *symptom, int64_t low, int64_t high);
void srch_leaderboard(Registry *reg, int64_t top_k);
void met_report(Registry *reg, const char *symptom);
#endif
