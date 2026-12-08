#ifndef RESORT_COMMON_H
#define RESORT_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_FACILITIES 512
#define MAX_SNAPSHOTS 2048
#define MAX_TOKENS 12
#define LIMIT_MAX 1000000000LL

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_FULL } StatusCode;
typedef struct { char id[20]; char kind[16]; int64_t cost; int64_t appeal; int64_t capacity; } Facility;
typedef struct { int64_t budget, target, reputation, ticks, guests, revenue; } State;
typedef struct { Facility items[MAX_FACILITIES]; int n; } Registry;
typedef struct { State state; Facility *items; int n; } Snapshot;
typedef struct { Snapshot items[MAX_SNAPSHOTS]; int n; } Journal;
typedef struct { State state; Registry registry; bool ready; } Ops;
typedef struct {
  char cmd[20];
  char keys[MAX_TOKENS][20];
  char vals[MAX_TOKENS][64];
  int n;
} Tokens;

const char *lex_parse(const char *line, Tokens *tokens);
const char *lex_get(const Tokens *tokens, const char *key);
const char *lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_id(const char *text, char *out);
const char *lex_kind(const char *text, char *out);
const char *lex_only(const Tokens *tokens, const char *const *allowed, int count);
const char *lex_require(const Tokens *tokens, const char *const *keys, int count);

Facility dom_make(const char *id, const char *kind, int64_t cost, int64_t appeal, int64_t capacity);
const char *dom_status(const State *state);
void dom_capture(const State *state, const Registry *registry, Snapshot *out);
void dom_restore(State *state, Registry *registry, const Snapshot *snapshot);
void dom_free(Snapshot *snapshot);

void reg_init(Registry *registry);
void reg_clear(Registry *registry);
Facility *reg_get(Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, Facility facility);
Facility *reg_update(Registry *registry, const char *id, int64_t appeal, int64_t capacity);
bool reg_remove(Registry *registry, const char *id);
size_t reg_count(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_dispose(Journal *journal);
bool jrn_reset(Journal *journal, const State *state, const Registry *registry);
bool jrn_record(Journal *journal, const State *state, const Registry *registry);
int jrn_version(const Journal *journal);
Snapshot *jrn_rollback(Journal *journal, int64_t steps);

const char *ops_init(Ops *ops, const Tokens *tokens, char *out, size_t cap);
const char *ops_build(Ops *ops, const Tokens *tokens, char *out, size_t cap);
const char *ops_update(Ops *ops, const Tokens *tokens, char *out, size_t cap);
const char *ops_remove(Ops *ops, const Tokens *tokens, char *out, size_t cap);
const char *ops_tick(Ops *ops, const Tokens *tokens, char *out, size_t cap);
const char *ops_rollback(Ops *ops, Journal *journal, const Tokens *tokens, char *out, size_t cap);

int srch_select(const Registry *registry, const char *kind, const char *sort_key, int64_t limit, Facility *out);
bool srch_valid_kind(const char *kind);
bool srch_valid_sort(const char *sort_key);
int64_t met_mean(const int64_t *values, int n);
int64_t met_median(const int64_t *values, int n);
int64_t met_percentile(const int64_t *values, int n, int percent);
int64_t met_outliers(const int64_t *values, int n);
void met_format(const Registry *registry, char *out, size_t cap);
#endif
