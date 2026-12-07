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

#define LEX_MAX_TOKENS 20
#define LEX_MAX_LINE 4096
#define REG_MAX_DOCS 512
#define DOC_ID_CAP 25
#define DOC_KIND_CAP 9
#define DOC_STYLE_CAP 10

typedef enum {
  ST_OK = 0,
  ST_SYNTAX,
  ST_BAD_ARG,
  ST_EXISTS,
  ST_NOT_FOUND,
  ST_EMPTY
} StatusCode;

typedef struct {
  char id[DOC_ID_CAP];
  char kind[DOC_KIND_CAP];
  char style[DOC_STYLE_CAP];
  int64_t words;
  int64_t tables;
  int64_t images;
  int64_t created;
  int64_t updated;
} Document;

typedef struct {
  Document docs[REG_MAX_DOCS];
  int count;
  int64_t version;
} Registry;

typedef struct {
  char storage[LEX_MAX_LINE];
  char *items[LEX_MAX_TOKENS];
  int count;
} TokenList;

typedef struct {
  char *keys[LEX_MAX_TOKENS];
  char *values[LEX_MAX_TOKENS];
  int count;
} PairList;

typedef struct {
  char **entries;
  int count;
  int capacity;
} Journal;

StatusCode lex_split(const char *line, TokenList *out);
StatusCode lex_pairs(TokenList *tokens, PairList *out,
                     const char *const *allowed, int nallowed);
StatusCode lex_exact(const PairList *pairs, const char *const *allowed,
                     int nallowed);
const char *lex_get(const PairList *pairs, const char *key);
StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const char *raw, char *out, size_t cap);

bool dom_kind_ok(const char *kind);
bool dom_style_ok(const char *style);
int64_t dom_score(const Document *doc);
bool dom_alert(const Document *doc);
char *dom_encode(const Registry *reg);
StatusCode dom_decode(const char *text, Registry *out);

void reg_init(Registry *reg);
bool reg_has(const Registry *reg, const char *id);
const Document *reg_get(const Registry *reg, const char *id);
StatusCode reg_put(Registry *reg, const Document *doc);
StatusCode reg_remove(Registry *reg, const char *id);
int reg_sorted_ids(const Registry *reg, Document *out);
int64_t reg_bump(Registry *reg);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, char *snapshot);
int jrn_depth(const Journal *journal);
StatusCode jrn_replay(Journal *journal, int steps, Registry *out);
void jrn_free(Journal *journal);

StatusCode ops_dispatch(const char *command, Registry *reg, Journal *journal,
                        TokenList *args);

StatusCode srch_filter(const Registry *reg, TokenList *args);
StatusCode srch_rank(const Registry *reg, TokenList *args);
StatusCode met_report(const Registry *reg);
StatusCode met_inspect(const Registry *reg, TokenList *args);

#endif
