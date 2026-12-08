#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_FINDS 1024
#define MAX_RUNS 512
#define TOKEN_MAX 64
#define TOKEN_COUNT 16
#define REPLY_LINES 32
#define REPLY_WIDTH 240

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_STEPS } StatusCode;
typedef struct { int64_t depth; int64_t oxygen; int64_t base_weight; } SiteProfile;
typedef struct {
    int id; char kind[16]; char site[16]; int64_t weight; int64_t value;
    int64_t turn; int collected; int hazard;
} Artifact;
typedef struct { int run; int64_t score; int64_t cargo; int64_t weight; int64_t turns; } RunRecord;
typedef struct {
    int64_t capacity; int64_t oxygen; char status[16]; char site[16];
    int64_t depth; int64_t turn; int64_t dives;
    int64_t cargo_count; int64_t cargo_weight; int64_t cargo_value;
    Artifact finds[MAX_FINDS]; int find_count;
    RunRecord runs[MAX_RUNS]; int run_count;
    int next_run; int initialized;
} Expedition;
typedef struct { char key[32]; char value[64]; } Field;
typedef struct { Field items[8]; int count; int ok; const char *bad; } Parsed;
typedef struct { char lines[REPLY_LINES][REPLY_WIDTH]; int count; int stop; } Response;
typedef struct { Expedition *state; } Registry;
typedef struct { Expedition *entries; int count; int capacity; } Journal;
typedef struct { Expedition state; Registry *registry; Journal *journal; } Operations;

int lex_tokenize(const char *line, char tokens[][TOKEN_MAX], int limit);
int lex_parse_i64(const char *text, int64_t *value);
Parsed lex_parse_fields(char tokens[][TOKEN_MAX], int start, int count);
int lex_field_int(const Parsed *parsed, const char *key, int64_t fallback,
                  int64_t low, int64_t high, int64_t *out);
const char *lex_extra(const Parsed *parsed, const char *const *allowed, int count);
const SiteProfile *dom_site_profile(const char *site);
void dom_create_expedition(Expedition *out, int64_t capacity, int64_t oxygen,
                           const Expedition *previous);
Artifact dom_make_artifact(const Expedition *state, const char *site);
void reg_init(Registry *registry, Expedition *state);
void reg_bind(Registry *registry, Expedition *state);
Artifact *reg_find(Registry *registry, int id);
Artifact *reg_add(Registry *registry, const Artifact *artifact);
void reg_collect(Registry *registry, Artifact *artifact);
void reg_archive(Registry *registry, const RunRecord *record);
void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, const Expedition *state);
int jrn_restore(Journal *journal, int steps, Expedition *target);
void ops_init(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out);
void ops_dive(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out);
void ops_collect(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out);
void ops_surface(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out);
void ops_rollback(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out);
void met_add(Response *out, const char *format, ...);
int srch_top_artifacts(const Expedition *state, int64_t min_value, int64_t limit,
                       Artifact output[], int capacity);
int srch_top_runs(const Expedition *state, int64_t limit, RunRecord output[], int capacity);
int64_t srch_collected_count(const Expedition *state);
void met_report(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out);
#endif
