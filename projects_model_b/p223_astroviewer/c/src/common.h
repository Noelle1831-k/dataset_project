#ifndef ASTRA_COMMON_H
#define ASTRA_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ASTRA_MAX_ID 16
#define ASTRA_MAX_TOKENS 16
#define ASTRA_MAX_PAIRS 16
#define ASTRA_CAPACITY 400
#define ASTRA_JOURNAL_LIMIT 2048
#define ASTRA_ROLLBACK_MAX 100
#define ASTRA_LIMIT_MAX 400
#define ASTRA_TOP_MAX 50
#define ASTRA_LINE_MAX 2048
#define ASTRA_ROW_MAX 160

#define RA_MIN 0
#define RA_MAX 35999
#define DEC_MIN (-9000)
#define DEC_MAX 9000
#define MAG_MIN (-500)
#define MAG_MAX 600
#define VISIBLE_MAG 60
#define PLANET_MAG_LO (-50)
#define PLANET_MAG_HI 120
#define OUTLIER_DELTA 250

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    KIND_STAR = 0,
    KIND_PLANET,
    KIND_GALAXY,
    KIND_NEBULA,
    KIND_CLUSTER,
    KIND_COUNT
} KindId;

typedef struct {
    char oid[ASTRA_MAX_ID + 1];
    char name[ASTRA_MAX_ID + 1];
    KindId kind;
    int64_t ra;
    int64_t dec;
    int64_t mag;
} Entity;

typedef struct {
    int is_text;
    char text[ASTRA_MAX_ID + 1];
    int64_t number;
} FieldValue;

typedef struct {
    const char *code;
} Fault;

typedef struct {
    char *items[ASTRA_MAX_TOKENS];
    int count;
} TokenList;

typedef struct {
    const char *key;
    const char *value;
} Pair;

typedef struct {
    Pair items[ASTRA_MAX_PAIRS];
    int count;
} PairSet;

typedef struct {
    Entity items[ASTRA_CAPACITY];
    int counts[KIND_COUNT];
    int live;
} Registry;

typedef struct {
    char action;
    int has_before;
    Entity before;
    char oid[ASTRA_MAX_ID + 1];
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    int count;
} Journal;

typedef struct {
    bool has_kind;
    KindId kind;
    int64_t maglo;
    int64_t maghi;
    int64_t declo;
    int64_t dechi;
    int64_t limit;
    char mode[8];
} FilterSpec;

typedef struct {
    int64_t total;
    int64_t counts[KIND_COUNT];
    int64_t mean_x100;
    int64_t median;
    int64_t p90;
    int64_t visible;
    int64_t outliers;
} Report;

/* lexer.c */
void fault_clear(Fault *fault);
bool fault_raised(const Fault *fault);
void fault_raise(Fault *fault, const char *code);
bool lex_charset_ok(const char *text, const char *allowed, size_t lo, size_t hi);
StatusCode lex_tokenize(char *line, TokenList *out, Fault *fault);
StatusCode lex_decode_int(const char *raw, int64_t lo, int64_t hi, int64_t *out, Fault *fault);
StatusCode lex_decode_id(const char *raw, char *out, Fault *fault);
StatusCode lex_decode_word(const char *raw, char *out, Fault *fault);
StatusCode lex_decode_kind(const char *raw, KindId *out, Fault *fault);
StatusCode lex_parse_pairs(TokenList *tokens, const char *const *allowed, int allowed_count,
                           PairSet *out, Fault *fault);
StatusCode lex_require_keys(const PairSet *pairs, const char *const *keys, int key_count,
                            Fault *fault);
const char *pair_get(const PairSet *pairs, const char *key);
void text_upper(char *text);
void i64_text(int64_t value, char *buf, size_t cap);
bool text_equals(const char *left, const char *right);

/* shared key tables (defined in domain.c) */
#define REGISTER_KEY_COUNT 6
#define UPDATE_KEY_COUNT 3
#define REMOVE_KEY_COUNT 1
#define UPDATE_FIELD_COUNT 5
extern const char *const REGISTER_KEYS[REGISTER_KEY_COUNT];
extern const char *const UPDATE_KEYS[UPDATE_KEY_COUNT];
extern const char *const REMOVE_KEYS[REMOVE_KEY_COUNT];
extern const char *const UPDATE_FIELDS[UPDATE_FIELD_COUNT];

/* domain.c */
StatusCode dom_parse_kind(const char *raw, KindId *out);
const char *dom_kind_name(KindId kind);
StatusCode dom_check_invariants(const Entity *ent, Fault *fault);
StatusCode dom_build_entity(const PairSet *pairs, Entity *out, Fault *fault);
StatusCode dom_decode_field(const char *field, const char *raw, FieldValue *out, Fault *fault);
StatusCode dom_apply_field(const Entity *ent, const char *field, const FieldValue *value,
                           Entity *out, Fault *fault);
void dom_render_value(const FieldValue *value, char *buf, size_t cap);
bool dom_is_visible(const Entity *ent);
void dom_render_row(const Entity *ent, char *buf, size_t cap);

/* registry.c */
void reg_init(Registry *reg);
int reg_size(const Registry *reg);
bool reg_is_full(const Registry *reg);
Entity *reg_get(Registry *reg, const char *oid);
const Entity *reg_get_const(const Registry *reg, const char *oid);
StatusCode reg_insert(Registry *reg, const Entity *ent, Fault *fault);
StatusCode reg_drop(Registry *reg, const char *oid, Entity *out, Fault *fault);
StatusCode reg_replace(Registry *reg, const Entity *ent, Fault *fault);
int reg_count_of(const Registry *reg, KindId kind);

/* journal.c */
int jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_depth(const Journal *journal);
void jrn_record_insert(Journal *journal, const char *oid);
void jrn_record_patch(Journal *journal, const Entity *before);
void jrn_record_delete(Journal *journal, const Entity *before);
StatusCode jrn_rollback(Registry *reg, Journal *journal, TokenList *tokens, Fault *fault);

/* ops.c */
StatusCode ops_register(Registry *reg, Journal *journal, TokenList *tokens, Fault *fault);
StatusCode ops_update(Registry *reg, Journal *journal, TokenList *tokens, Fault *fault);
StatusCode ops_remove(Registry *reg, Journal *journal, TokenList *tokens, Fault *fault);
StatusCode ops_rollback(Registry *reg, Journal *journal, TokenList *tokens, Fault *fault);

/* search.c */
StatusCode srch_parse_filter(TokenList *tokens, FilterSpec *out, Fault *fault);
int srch_apply_filter(const Registry *reg, const FilterSpec *spec, Entity *out, int cap);
StatusCode srch_run_filter(const Registry *reg, TokenList *tokens, Fault *fault);
StatusCode srch_run_top(const Registry *reg, TokenList *tokens, Fault *fault);

/* metrics.c */
int64_t met_trunc_div(int64_t num, int64_t den);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int pct);
StatusCode met_evaluate(const Registry *reg, Report *out);
StatusCode met_run_report(const Registry *reg, TokenList *tokens, Fault *fault);

/* main.c */
StatusCode handle_command(Registry *reg, Journal *journal, TokenList *tokens,
                          Fault *fault, bool *stop);
int main(void);

#endif /* ASTRA_COMMON_H */
