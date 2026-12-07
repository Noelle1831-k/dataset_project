#ifndef PLANNER_COMMON_H
#define PLANNER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define LEX_TOKEN_MAX 64
#define LEX_MAX_TOKENS 10
#define LEX_MAX_FIELDS 8
#define LEX_WORD_MAX 32
#define LEX_LINE_MAX 512

#define DOM_ID_MAX 12
#define DOM_NAME_MAX 16
#define DOM_ROLE_MAX 16
#define DOM_CODE_MAX 24

#define REG_MAX_ITEMS 256
#define JRN_STACK_MAX 32

#define OUT_MAX_LINES 320
#define OUT_LINE_MAX 200

typedef enum {
  ST_OK = 0,
  ST_BAD_ARG,
  ST_NOT_FOUND,
  ST_EMPTY
} StatusCode;

typedef struct {
  char key[LEX_WORD_MAX];
  char value[LEX_TOKEN_MAX];
} LexPair;

typedef struct {
  LexPair pairs[LEX_MAX_FIELDS];
  int count;
} LexFields;

typedef struct {
  char cid[DOM_ID_MAX];
  char name[DOM_NAME_MAX];
  char role[DOM_ROLE_MAX];
} DomIdentity;

typedef struct {
  char cid[DOM_ID_MAX];
  char name[DOM_NAME_MAX];
  char role[DOM_ROLE_MAX];
  int64_t lvl;
  int64_t xp;
  int64_t attr;
  int64_t skill;
  int64_t pool;
} DomCharacter;

typedef struct {
  int64_t attr;
  int64_t skill;
  int64_t pool;
} DomSnapshot;

typedef struct {
  DomCharacter items[REG_MAX_ITEMS];
  int count;
  int64_t mutations;
} RegRegistry;

typedef struct {
  char cid[DOM_ID_MAX];
  DomSnapshot snaps[JRN_STACK_MAX];
  int depth;
} JrnStack;

typedef struct {
  JrnStack stacks[REG_MAX_ITEMS];
  int count;
  int64_t pushes;
  int64_t replays;
} JrnJournal;

typedef struct {
  char lines[OUT_MAX_LINES][OUT_LINE_MAX];
  int count;
} OutLines;

typedef struct {
  bool has_role;
  char role[DOM_ROLE_MAX];
  const DomCharacter *rows[REG_MAX_ITEMS];
  int count;
} SrchResult;

typedef struct {
  const DomCharacter *hero;
  int64_t value;
} SrchRankRow;

typedef struct {
  char metric[DOM_ROLE_MAX];
  SrchRankRow rows[REG_MAX_ITEMS];
  int count;
  int total;
} SrchRank;

typedef struct {
  int64_t count;
  int64_t mean;
  int64_t median;
  int64_t p90;
  int64_t min_value;
  int64_t max_value;
  int64_t outliers;
} MetStats;

typedef struct {
  RegRegistry registry;
  JrnJournal journal;
} OpsEngine;

const char *lex_split(const char *line, char *head, char tokens[][LEX_TOKEN_MAX],
                      int *count);
const char *lex_fields(const char tokens[][LEX_TOKEN_MAX], int count,
                       LexFields *out);
const char *lex_require(const LexFields *fields, const char *const *allowed,
                        int allowed_count);
const char *lex_int(const LexFields *fields, const char *key, int64_t low,
                    int64_t high, bool required, int64_t fallback, int64_t *out);
const char *lex_word(const LexFields *fields, const char *key, size_t low,
                     size_t high, char *out, size_t cap);
const char *lex_enum(const LexFields *fields, const char *key,
                     const char *const *table, int table_count,
                     const char *code, char *out, size_t cap);
const char *lex_text(const LexFields *fields, const char *key);

int64_t dom_base_pool(int64_t level);
int dom_role_weights(const char *role, int64_t *attr_pct, int64_t *skill_pct);
int dom_path_weights(const char *path, int64_t *attr_pct, int64_t *skill_pct);
int64_t dom_power_of(const char *role, int64_t attr, int64_t skill, int64_t lvl,
                     int64_t xp);
const char *dom_tier_of(int64_t power);
int dom_role_count(void);
const char *dom_role_name(int index);
int dom_path_count(void);
const char *dom_path_name(int index);
void dom_snapshot(const DomCharacter *hero, DomSnapshot *out);
void dom_restore(DomCharacter *hero, const DomSnapshot *snap);

void reg_init(RegRegistry *reg);
const char *reg_add(RegRegistry *reg, const DomCharacter *hero);
DomCharacter *reg_get(RegRegistry *reg, const char *cid);
void reg_note(RegRegistry *reg);
int reg_size(const RegRegistry *reg);
int reg_order(const RegRegistry *reg, const DomCharacter **out);
int reg_roles(const RegRegistry *reg, char out[][DOM_ROLE_MAX]);
int reg_members(const RegRegistry *reg, const char *role,
                const DomCharacter **out);

void jrn_init(JrnJournal *journal);
void jrn_record(JrnJournal *journal, const char *cid, const DomSnapshot *snap);
int jrn_replay(JrnJournal *journal, const char *cid, DomSnapshot *out);
int jrn_depth(const JrnJournal *journal, const char *cid);

void ops_init(OpsEngine *engine);
const char *ops_register(OpsEngine *engine, const LexFields *fields,
                         OutLines *out);
const char *ops_invest(OpsEngine *engine, const LexFields *fields, OutLines *out);
const char *ops_plan(OpsEngine *engine, const LexFields *fields, OutLines *out);
const char *ops_rollback(OpsEngine *engine, const LexFields *fields,
                         OutLines *out);

int64_t srch_measure(const DomCharacter *hero, const char *metric);
const char *srch_filter(const RegRegistry *reg, const LexFields *fields,
                        SrchResult *out);
const char *srch_rank(const RegRegistry *reg, const LexFields *fields,
                      SrchRank *out);

void met_out_reset(OutLines *out);
void met_out_push(OutLines *out, const char *fmt, ...);
const char *met_render_filter(const SrchResult *result, OutLines *out);
const char *met_render_rank(const SrchRank *rank, OutLines *out);
const char *met_render_report(const RegRegistry *reg, const LexFields *fields,
                              OutLines *out);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *ordered, int count);
int64_t met_percentile(const int64_t *ordered, int count, int pct);
int64_t met_outliers(const int64_t *values, int count, int64_t mean);
void met_summarize(int64_t *values, int count, MetStats *out);

#endif
