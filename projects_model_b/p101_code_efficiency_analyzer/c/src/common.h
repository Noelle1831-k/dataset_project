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

#define MAX_TOKENS 12
#define MAX_FIELDS 12
#define KEY_CAP 32
#define VALUE_CAP 64
#define VERB_CAP 16
#define LINE_CAP 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char key[KEY_CAP];
    char value[VALUE_CAP];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    char verb[VERB_CAP];
    char words[MAX_TOKENS][VALUE_CAP];
    int count;
} Line;

typedef struct {
    int64_t rid;
    char lang[8];
    int64_t time;
    int64_t space;
    int64_t loops;
    int64_t depth;
    int64_t seq;
} Record;

typedef struct {
    Record *items;
    size_t size;
    size_t cap;
} RecordList;

typedef struct {
    Record *items;
    size_t size;
    size_t cap;
    int64_t seq;
    int64_t mutations;
} Registry;

typedef enum {
    EK_REGISTER = 0,
    EK_UPDATE,
    EK_REMOVE
} EntryKind;

typedef struct {
    EntryKind kind;
    int64_t rid;
    bool has_before;
    bool has_after;
    Record before;
    Record after;
} Entry;

typedef struct {
    Entry *items;
    size_t size;
    size_t cap;
} Journal;

typedef struct {
    char **items;
    size_t size;
    size_t cap;
} StrList;

typedef struct {
    bool has_lang;
    char lang[8];
    bool has_class;
    char cls[16];
    bool has_min;
    bool has_max;
    int64_t min_eff;
    int64_t max_eff;
    int sort_index;
    bool desc;
} FilterSpec;

typedef struct {
    int top;
    int metric_index;
} BoardArgs;

/* lexer.c */
const char *lex_parse_line(const char *raw, Line *line);
const char *lex_parse_fields(const Line *line, Fields *fields);
const char *lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_require(const Fields *fields, const char *key, const char **out);
const char *lex_require_choice(const Fields *fields, const char *key,
                              const char *const *options, int count,
                              char *out, size_t cap);
const char *lex_reject_extra(const Fields *fields, const char *const *allowed, int count);
bool lex_has(const Fields *fields, const char *key);

/* domain.c */
int dom_field_index(const char *name);
int dom_lang_index(const char *value);
int dom_class_index(const char *value);
int dom_sort_index(const char *value);
int dom_metric_index(const char *value);
const char *dom_classify(int64_t ops);
int64_t dom_efficiency(const Record *record);
const char *dom_verdict(int64_t score);
int64_t dom_total_units(const Record *record);
const char *dom_build_record(Record *out, int64_t rid, const char *lang,
                            int64_t time, int64_t space, int64_t loops,
                            int64_t depth, int64_t seq);

/* registry.c */
void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_contains(const Registry *reg, int64_t rid);
int reg_add(Registry *reg, const Record *record);
int reg_replace(Registry *reg, const Record *record);
const Record *reg_get(const Registry *reg, int64_t rid);
Record *reg_get_mut(Registry *reg, int64_t rid);
int reg_remove(Registry *reg, int64_t rid);
size_t reg_count(const Registry *reg);
int64_t reg_next_seq(Registry *reg);
void reg_count_mutation(Registry *reg);
void rl_init(RecordList *list);
void rl_free(RecordList *list);
int rl_push(RecordList *list, const Record *record);
void reg_records(const Registry *reg, RecordList *out);

/* journal.c */
void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_push_register(Journal *journal, const Record *after);
void jrn_push_update(Journal *journal, const Record *before, const Record *after);
void jrn_push_remove(Journal *journal, const Record *before);
size_t jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int limit);

/* ops.c */
const char *ops_register(Registry *reg, Journal *journal, const Fields *fields,
                        StrList *lines);
const char *ops_update(Registry *reg, Journal *journal, const Fields *fields,
                      StrList *lines);
const char *ops_remove(Registry *reg, Journal *journal, const Fields *fields,
                      StrList *lines);
const char *ops_rollback(Registry *reg, Journal *journal, const Fields *fields,
                        StrList *lines);

/* search.c */
const char *srch_read_spec(const Fields *fields, FilterSpec *spec);
bool srch_accepts(const Record *record, const FilterSpec *spec);
int64_t srch_sort_value(const Record *record, int key);
int64_t srch_metric_value(const Record *record, int metric_index);
void srch_select(const RecordList *records, const FilterSpec *spec, RecordList *out);
void srch_leaderboard(const RecordList *records, int metric_index, int top,
                      RecordList *out);
const char *srch_read_board_args(const Fields *fields, BoardArgs *args);

/* metrics.c */
void out_init(StrList *list);
void out_free(StrList *list);
void out_push(StrList *list, const char *text);
void met_row(StrList *lines, const Record *record);
void met_rank(StrList *lines, int position, const Record *record,
              int metric_index, int64_t value);
void met_report(StrList *lines, const Record *record);
void met_filter_header(StrList *lines, size_t count);
void met_board_header(StrList *lines, size_t count, int metric_index);
void met_inspect(StrList *lines, const RecordList *records, const Registry *reg,
                 const Journal *journal);

#endif
