#ifndef CYBERDEFENDER_COMMON_H
#define CYBERDEFENDER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKEN_LEN 64
#define MAX_TOKENS 64
#define MAX_INPUT_LINE 4096
#define MAX_LINE 256
#define MAX_OUT_LINES 512
#define MAX_RECORDS 512
#define MAX_JOURNAL 4096
#define MAX_PAIRS 8

typedef enum {
  ST_OK = 0,
  ST_BAD_ARG,
  ST_NOT_FOUND,
  ST_EMPTY,
  ST_SYNTAX,
  ST_DUPLICATE,
  ST_EXISTS,
  ST_TRANSITION,
  ST_FULL
} StatusCode;

typedef struct {
  char id[16];
  int severity;
  int confidence;
  char source[32];
  char status[10];
  int64_t revision;
} Threat;

typedef struct {
  Threat items[MAX_RECORDS];
  int count;
  int mutations;
} Registry;

typedef struct {
  bool is_delete;
  Threat previous;
} JournalEntry;

typedef struct {
  JournalEntry entries[MAX_JOURNAL];
  int depth;
} JournalLog;

typedef struct {
  Registry registry;
  JournalLog journal;
} Engine;

typedef struct {
  char key[24];
  char value[MAX_TOKEN_LEN];
} Pair;

typedef struct {
  Pair items[MAX_PAIRS];
  int count;
} PairList;

typedef struct {
  char lines[MAX_OUT_LINES][MAX_LINE];
  int count;
} LineSink;

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN_LEN]);
StatusCode lex_parse_uint(const char *token, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_id(const char *token, char *out);
StatusCode lex_parse_source(const char *token, char *out);
StatusCode lex_parse_pairs(char tokens[][MAX_TOKEN_LEN], int start, int end,
                           const char *allowed[], int allowed_count, PairList *out);
StatusCode lex_require(const PairList *pairs, const char *names[], int count);
const char *lex_find(const PairList *pairs, const char *key);

int64_t dom_risk(const Threat *threat);
StatusCode dom_make_threat(const char *id, int severity, int confidence,
                           const char *source, Threat *out);
StatusCode dom_parse_status(const char *token, char *out);
StatusCode dom_parse_filter_status(const char *token, char *out);
bool dom_transition_allowed(const char *old_status, const char *new_status);
bool dom_should_alert(const Threat *threat);
void dom_alert_line(const Threat *threat, char *out);

void reg_init(Registry *registry);
bool reg_has(const Registry *registry, const char *id);
Threat *reg_get(Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Threat *threat);
StatusCode reg_put(Registry *registry, const Threat *threat);
bool reg_remove(Registry *registry, const char *id);
void reg_snapshot(const Registry *registry, Threat *out, int *count);
int reg_count(const Registry *registry);

void jrn_init(JournalLog *journal);
StatusCode jrn_record_restore(JournalLog *journal, const Threat *previous);
StatusCode jrn_record_delete(JournalLog *journal, const Threat *previous);
int jrn_depth(const JournalLog *journal);
StatusCode jrn_rollback(JournalLog *journal, Registry *registry, int count,
                        int *applied, int *remaining);

StatusCode ops_register(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                        int start, int end, LineSink *sink);
StatusCode ops_update(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                      int start, int end, LineSink *sink);
StatusCode ops_remove(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                      int start, int end, LineSink *sink);
StatusCode ops_rollback(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                        int start, int end, LineSink *sink);

bool srch_matches(const Threat *threat, const char *status, int min_severity,
                  int min_confidence, const char *source, bool has_source);
int srch_filter(const Threat *records, int count, const char *status,
                int min_severity, int min_confidence, const char *source,
                bool has_source, int limit, Threat *out);
int srch_top_open(const Threat *records, int count, int limit, Threat *out);

typedef struct {
  int64_t total;
  int64_t open;
  int64_t mitigated;
  int64_t ignored;
  int64_t critical;
  int64_t mean;
  int64_t median;
  int64_t max_risk;
} ReportStats;

void met_compute(const Threat *records, int count, ReportStats *stats);
void met_format_record(const Threat *threat, char *out);
void met_format_rank(int rank, const Threat *threat, char *out);
void met_format_report(const ReportStats *stats, char *out);

const char *st_code(StatusCode status);

#endif
