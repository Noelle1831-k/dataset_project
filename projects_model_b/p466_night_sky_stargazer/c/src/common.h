#ifndef STARGAZER_COMMON_H
#define STARGAZER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_OBJECTS 128
#define MAX_TOKENS 16
#define LINE_CAP 1024
#define KIND_COUNT 4

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_BAD_ID, ST_BAD_FIELD, ST_NOT_FOUND,
    ST_EXISTS, ST_SYNTAX, ST_ROLLBACK_RANGE, ST_CAPACITY, ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[17];
    char kind[16];
    int64_t magnitude;
    int64_t ra;
    int64_t dec;
    char constellation[21];
} Celestial;

typedef struct {
    Celestial items[MAX_OBJECTS];
    int count;
} Registry;

typedef struct {
    Registry states[MAX_OBJECTS];
    int count;
} Journal;

typedef struct {
    bool has_kind, has_constellation;
    bool has_mag_min, has_mag_max, has_ra_min, has_ra_max;
    bool has_dec_min, has_dec_max;
    char kind[16];
    char constellation[21];
    int64_t mag_min, mag_max, ra_min, ra_max, dec_min, dec_max;
} SearchSpec;

const char *status_code(StatusCode code);

int lex_split(char *line, char **tokens, int cap);
int lex_int(const char *text, int64_t low, int64_t high, int64_t *value);
int lex_identifier(const char *text, char *out, size_t cap);
int lex_name(const char *text, char *out, size_t cap, bool allow_dash);
bool lex_pair(char *token, char **key, char **value);

StatusCode dom_build(char **fields, int n, Celestial *out);
StatusCode dom_apply(const Celestial *base, char **changes, int n, Celestial *out);

void reg_init(Registry *registry);
Celestial *reg_get(Registry *registry, const char *id);
bool reg_contains(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Celestial *object);
StatusCode reg_replace(Registry *registry, const Celestial *object);
StatusCode reg_remove(Registry *registry, const char *id);
void reg_snapshot(Registry *target, const Registry *source);
void reg_restore(Registry *target, const Registry *source);
int reg_count(const Registry *registry);
void reg_kind_counts(const Registry *registry, int counts[KIND_COUNT]);
int reg_north(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_push(Journal *journal, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, int steps, Registry *restored);

StatusCode ops_register(Registry *registry, Journal *journal, char **args, int n,
                        char *out_id, size_t cap);
StatusCode ops_update(Registry *registry, Journal *journal, char **args, int n,
                      char *out_id, size_t cap);
StatusCode ops_remove(Registry *registry, Journal *journal, char **args, int n,
                      char *out_id, size_t cap);
StatusCode ops_rollback(Registry *registry, Journal *journal, int steps);

StatusCode srch_parse(SearchSpec *spec, char **tokens, int n);
bool srch_matches(const Celestial *object, const SearchSpec *spec);
int srch_filter(const Registry *registry, const SearchSpec *spec,
                const Celestial **out, int cap);
int srch_topk(const Registry *registry, int limit, const Celestial **out, int cap);

void met_format(const Celestial *object, char *out, size_t cap);
void met_report(const Registry *registry, char *out, size_t cap);

#endif
