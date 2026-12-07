#ifndef VISUALIZER_COMMON_H
#define VISUALIZER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 24
#define LEX_TOKEN_SIZE 64
#define LEX_MAX_PAIRS 16
#define LEX_KEY_SIZE 32
#define REG_MAX_CONCEPTS 512
#define JRN_MAX_ENTRIES 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char concept_id[32];
    char field_name[16];
    int64_t difficulty;
    int64_t depth;
    char title[64];
    int64_t seq;
} Concept;

typedef struct {
    char items[LEX_MAX_TOKENS][LEX_TOKEN_SIZE];
    int count;
} TokenList;

typedef struct {
    char key[LEX_KEY_SIZE];
    char value[LEX_TOKEN_SIZE];
} KeyValue;

typedef struct {
    KeyValue items[LEX_MAX_PAIRS];
    int count;
} PairList;

typedef struct {
    Concept items[REG_MAX_CONCEPTS];
    int count;
    int64_t next_seq;
} Registry;

typedef enum {
    JRN_REGISTER = 1,
    JRN_UPDATE = 2,
    JRN_REMOVE = 3
} JournalKind;

typedef struct {
    JournalKind kind;
    char concept_id[32];
    bool has_before;
    Concept before;
} JournalEntry;

typedef struct {
    JournalEntry entries[JRN_MAX_ENTRIES];
    int count;
} Journal;

typedef struct {
    int total;
    int shown;
    Concept rows[REG_MAX_CONCEPTS];
} FilterResult;

typedef struct {
    int count;
    int fields;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t maximum;
    int64_t minimum;
} ReportSummary;

void lex_set_error(const char **err, const char *code);
int lex_tokenize(char *line, TokenList *out);
void lex_upper_copy(const char *source, char *target, size_t target_size);
void lex_lower_copy(const char *source, char *target, size_t target_size);
StatusCode lex_parse_int(const char *text, int64_t *value);
StatusCode lex_parse_range(const char *text, int64_t lower, int64_t upper, int64_t *value);
StatusCode lex_parse_pairs(const TokenList *tokens, int start,
                           const char *const *allowed, int allowed_count,
                           PairList *out, const char **err);
const char *lex_pair_value(const PairList *pairs, const char *key);

StatusCode dom_normalize_id(const char *raw, char *out, const char **err);
StatusCode dom_normalize_title(const char *raw, char *out, const char **err);
StatusCode dom_normalize_field(const char *raw, char *out, const char **err);
StatusCode dom_decode_difficulty(const char *raw, int64_t *out, const char **err);
StatusCode dom_decode_depth(const char *raw, int64_t *out, const char **err);
StatusCode dom_make_concept(const char *raw_id, const char *raw_field,
                            const char *raw_difficulty, const char *raw_depth,
                            const char *raw_title, int64_t seq,
                            Concept *out, const char **err);
StatusCode dom_with_updates(const Concept *concept, const PairList *pairs,
                            Concept *out, const char **err);
int64_t dom_score(const Concept *concept);

void reg_init(Registry *registry);
int reg_count(const Registry *registry);
int64_t reg_next_seq(Registry *registry);
const Concept *reg_find(const Registry *registry, const char *concept_id);
StatusCode reg_get(const Registry *registry, const char *concept_id,
                   Concept *out, const char **err);
StatusCode reg_add(Registry *registry, const Concept *concept, const char **err);
StatusCode reg_put(Registry *registry, const Concept *concept, const char **err);
StatusCode reg_remove(Registry *registry, const char *concept_id,
                      Concept *out, const char **err);
int reg_field_count(const Registry *registry);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, JournalKind kind, const char *concept_id,
                      const Concept *before, const char **err);
int jrn_size(const Journal *journal);
bool jrn_empty(const Journal *journal);
bool jrn_pop(Journal *journal, JournalEntry *out);

StatusCode ops_register(Registry *registry, Journal *journal,
                        const TokenList *tokens, Concept *out, const char **err);
StatusCode ops_update(Registry *registry, Journal *journal,
                      const TokenList *tokens, Concept *out, const char **err);
StatusCode ops_remove(Registry *registry, Journal *journal,
                      const TokenList *tokens, Concept *out, const char **err);
StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const TokenList *tokens, int64_t *reverted, const char **err);

StatusCode srch_filter(const Registry *registry, const TokenList *tokens,
                       FilterResult *out, const char **err);
StatusCode srch_leaderboard(const Registry *registry, const TokenList *tokens,
                            Concept *rows, int *row_count, const char **err);

void met_summary(const int64_t *scores, int count, ReportSummary *summary);
void met_report(const Registry *registry, ReportSummary *summary);
void met_format_concept(const Concept *concept, char *buffer, size_t size);
void met_format_report(const ReportSummary *summary, char *buffer, size_t size);

#endif
