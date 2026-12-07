#ifndef SECUREDETECT_COMMON_H
#define SECUREDETECT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ARGS 8
#define KEY_SIZE 32
#define VALUE_SIZE 64
#define ID_SIZE 25
#define WORD_SIZE 33
#define STATUS_SIZE 10
#define LINE_SIZE 256
#define MAX_OUTPUT 600
#define MAX_SNAPSHOTS 1000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DUPLICATE,
    ST_RANGE,
    ST_VALUE,
    ST_ROLLBACK_RANGE,
    ST_FILTER_CONFLICT,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char command[KEY_SIZE];
    char keys[MAX_ARGS][KEY_SIZE];
    char values[MAX_ARGS][VALUE_SIZE];
    int count;
} ParsedLine;

typedef struct {
    char lines[MAX_OUTPUT][LINE_SIZE];
    int count;
} Response;

typedef struct {
    char ident[ID_SIZE];
    char category[WORD_SIZE];
    int64_t severity;
    int64_t confidence;
    char source[WORD_SIZE];
    char status[STATUS_SIZE];
} Threat;

typedef struct {
    Threat *items;
    int count;
    int capacity;
    int64_t revision;
} Registry;

typedef struct {
    Registry *snapshots;
    int count;
    int capacity;
} JournalLog;

typedef struct {
    int64_t total;
    int64_t open;
    int64_t mitigated;
    int64_t ignored;
    int64_t alerts;
} Aggregates;

typedef struct {
    int64_t mean;
    int64_t median;
    int64_t p95;
    int64_t maximum;
    int64_t minimum;
} ScoreStats;

StatusCode lex_tokenize(const char *line, ParsedLine *out, const char **err);
const char *lex_arg(const ParsedLine *line, const char *key);
bool lex_has(const ParsedLine *line, const char *key);
StatusCode lex_check_args(const ParsedLine *line, const char *allowed[], int nallowed,
                          const char *required[], int nrequired, const char **err);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out,
                   const char **err);
StatusCode lex_id(const char *text, char out[ID_SIZE], const char **err);
StatusCode lex_word(const char *text, char out[WORD_SIZE], const char **err);
StatusCode lex_status(const char *text, char out[STATUS_SIZE], const char **err);
void lex_upper(char *text);
void lex_lower(char *text);

int64_t dom_score(const Threat *threat);
bool dom_alert(const Threat *threat);
StatusCode dom_build(const ParsedLine *line, Threat *out, const char **err);
StatusCode dom_update(const Threat *threat, const char *field, const char *value,
                      Threat *out, const char **err);
void dom_row(const Threat *threat, char *buffer, size_t size);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
StatusCode reg_add(Registry *registry, const Threat *threat, const char **err);
const Threat *reg_find(const Registry *registry, const char *ident);
StatusCode reg_replace(Registry *registry, const Threat *threat, const char **err);
StatusCode reg_remove(Registry *registry, const char *ident, const char **err);
StatusCode reg_clone(const Registry *source, Registry *out, const char **err);
void reg_restore(Registry *registry, const Registry *snapshot);
Aggregates reg_count(const Registry *registry);

void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
StatusCode jrn_record(JournalLog *journal, const Registry *registry, const char **err);
StatusCode jrn_rollback(JournalLog *journal, Registry *registry, int64_t steps,
                        const char **err);
int64_t jrn_depth(const JournalLog *journal);

StatusCode srch_filter(const Registry *registry, const ParsedLine *line, Threat ***rows,
                       int *count, const char **err);
StatusCode srch_leaderboard(const Registry *registry, const ParsedLine *line, Threat ***rows,
                            int *count, int64_t *limit, const char **err);

ScoreStats met_summarize(const int64_t *values, int count);
void met_render_report(const Registry *registry, char *buffer, size_t size);

void resp_reset(Response *response);
StatusCode resp_add(Response *response, const char *line, const char **err);
StatusCode ops_dispatch(Registry *registry, JournalLog *journal, const ParsedLine *line,
                        Response *response, const char **err);

#endif
