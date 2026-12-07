#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#define FM_MAX_WORD 16
#define FM_MAX_PID 16
#define FM_MAX_INTERESTS 8
#define FM_MAX_TOKENS 16
#define FM_MAX_TOKEN 128
#define FM_MAX_PROFILES 1024
#define FM_MAX_JOURNAL 1024
#define FM_MIN_AGE 18
#define FM_MAX_AGE 99
typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_DUPLICATE, ST_UNKNOWN } StatusCode;
typedef struct { char items[FM_MAX_INTERESTS][FM_MAX_WORD]; int count; } StringList;
typedef struct {
    char pid[FM_MAX_PID];
    int age;
    char city[FM_MAX_WORD];
    char interests[FM_MAX_INTERESTS][FM_MAX_WORD];
    int interest_count;
    char status[8];
} Profile;
typedef struct { char tokens[FM_MAX_TOKENS][FM_MAX_TOKEN]; int count; } TokenList;
typedef struct { Profile items[FM_MAX_PROFILES]; int count; } Registry;
typedef struct { char kind[10]; char pid[FM_MAX_PID]; bool has_before; Profile before; } JournalEntry;
typedef struct { JournalEntry entries[FM_MAX_JOURNAL]; int count; } Journal;
typedef struct { Registry *reg; Journal *jrn; } OpsContext;
typedef struct { int score; int shared; char pid[FM_MAX_PID]; } MatchRow;
typedef struct { char name[FM_MAX_WORD]; int count; } InterestCount;
typedef struct { int profiles; int active; int mean_age; int median_age; int cities; InterestCount top[3]; int top_count; } Metrics;
int lex_tokenize(const char *line, TokenList *out);
int lex_word(const char *text, char *out, size_t cap);
int lex_id(const char *text, char *out, size_t cap);
int lex_int(const char *text, int low, int high, int *out);
int lex_interests(const char *text, StringList *out);
int dom_set_text(char *dst, size_t cap, const char *src);
int dom_build_profile(Profile *out, const char *pid, int age, const char *city, const StringList *list);
int dom_shared_count(const Profile *left, const Profile *right);
int dom_compatibility(const Profile *left, const Profile *right, int *shared);
void reg_init(Registry *reg);
int reg_add(Registry *reg, const Profile *profile);
Profile *reg_find(Registry *reg, const char *pid);
const Profile *reg_find_const(const Registry *reg, const char *pid);
int reg_replace(Registry *reg, const Profile *profile);
int reg_remove(Registry *reg, const char *pid);
int reg_active(const Registry *reg, Profile *out, int capacity);
int reg_count(const Registry *reg);
int reg_active_count(const Registry *reg);
int reg_distinct_cities(const Registry *reg);
void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *kind, const char *pid, const Profile *before);
int jrn_depth(const Journal *journal);
int jrn_pop(Journal *journal, JournalEntry *out);
StatusCode ops_register(OpsContext *ctx, const char *pid, int age, const char *city, const StringList *list);
StatusCode ops_update(OpsContext *ctx, const char *pid, int age, const char *city, const StringList *list);
StatusCode ops_remove(OpsContext *ctx, const char *pid);
StatusCode ops_rollback(OpsContext *ctx, int steps, int *applied, int *remaining);
int srch_rank(const Registry *reg, const char *pid, MatchRow *rows, int capacity);
int srch_filter(const Registry *reg, int low, int high, const char *city, const char *interest, Profile *out, int capacity);
void met_compute(const Registry *reg, Metrics *metrics);
void met_print_matches(const MatchRow *rows, int count, int limit);
void met_print_filter(const Profile *profiles, int count);
void met_print_report(const Metrics *metrics);
