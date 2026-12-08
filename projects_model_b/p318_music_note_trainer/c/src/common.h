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

#define LEX_MAX_TOKENS 16
#define LEX_VAL_MAX 64
#define LEX_KEY_MAX 16
#define ARG_SLOTS 6
#define ID_MAX 16
#define REG_MAX_ITEMS 256
#define REG_MAX_LAT 8192
#define JRN_MAX_ENTRIES 4096

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_SYNTAX, ST_NOT_FOUND, ST_DUPLICATE, ST_JOURNAL } StatusCode;

typedef enum { MODE_NOTE = 1, MODE_INTERVAL = 2 } Mode;

typedef struct {
    char id[ID_MAX];
    Mode mode;
    int64_t level;
    int64_t seed;
    int64_t signature;
    int64_t attempts;
    int64_t correct;
    int64_t streak;
    int64_t best_streak;
    int64_t latency_total;
    int64_t level_ups;
} Exercise;

typedef struct {
    char key[ARG_SLOTS][LEX_KEY_MAX];
    char value[ARG_SLOTS][LEX_VAL_MAX];
    int count;
} ArgList;

typedef struct {
    Exercise items[REG_MAX_ITEMS];
    int count;
    int64_t latencies[REG_MAX_LAT];
    int lat_count;
} Registry;

typedef struct {
    int kind;
    char eid[ID_MAX];
    Exercise snapshot;
    int64_t latency_size;
} JournalEntry;

typedef struct {
    JournalEntry entries[JRN_MAX_ENTRIES];
    int count;
} JournalLog;

typedef struct {
    int64_t value;
    int64_t accuracy;
    int64_t attempts;
    const char *eid;
} RankRow;

StatusCode lex_tokenize(const char *line, char tokens[][LEX_VAL_MAX], int max_tokens, int *count);
StatusCode lex_split_kv(const char *raw, char *key, size_t key_cap, char *value, size_t value_cap);
StatusCode lex_parse_args(char tokens[][LEX_VAL_MAX], int count,
                          const char *const required[], int required_count, ArgList *out);
const char *arg_get(const ArgList *args, const char *key);
StatusCode lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_id(const char *raw, char *out, size_t cap);

StatusCode dom_parse_mode(const char *text, Mode *out);
const char *dom_mode_label(Mode mode);
int64_t dom_signature(const char *eid);
Exercise dom_build_exercise(const char *eid, Mode mode, int64_t level, int64_t seed);
int64_t dom_expected_answer(const Exercise *ex, int64_t q);
int64_t dom_accuracy_bp(int64_t correct, int64_t attempts);

void reg_init(Registry *reg);
StatusCode reg_add(Registry *reg, const Exercise *ex);
bool reg_remove(Registry *reg, const char *eid);
Exercise *reg_get(Registry *reg, const char *eid);
bool reg_has(const Registry *reg, const char *eid);
int reg_count(const Registry *reg);
int64_t reg_total_attempts(const Registry *reg);
int64_t reg_total_correct(const Registry *reg);
void reg_record_latency(Registry *reg, int64_t value);
int64_t reg_latency_count(const Registry *reg);
void reg_truncate_latency(Registry *reg, int64_t size);
void reg_restore(Registry *reg, const Exercise *ex);
int reg_sorted_ids(const Registry *reg, const char **ids, int cap);

void jrn_init(JournalLog *jrn);
void jrn_record_create(JournalLog *jrn, const char *eid);
void jrn_record_answer(JournalLog *jrn, const char *eid, const Exercise *snapshot, int64_t latency_size);
int jrn_count(const JournalLog *jrn);
int64_t jrn_replay(JournalLog *jrn, Registry *reg, int64_t steps);

StatusCode ops_register(Registry *reg, JournalLog *jrn, const char *eid, Mode mode,
                        int64_t level, int64_t seed, char *out, size_t cap);
StatusCode ops_answer(Registry *reg, JournalLog *jrn, const char *eid, int64_t value,
                      int64_t latency, char *out, size_t cap);
StatusCode ops_rollback(Registry *reg, JournalLog *jrn, int64_t steps, char *out, size_t cap);

bool srch_in_mode(const Exercise *ex, const char *mode);
int srch_filter(const Registry *reg, const char *mode, int64_t min_level, int64_t max_level,
                const Exercise **out, int cap);
int64_t srch_metric_value(const Exercise *ex, const char *by);
int srch_leaderboard(const Registry *reg, int64_t k, const char *by, RankRow *out, int cap);

int64_t met_mean(const int64_t *samples, int count);
int64_t met_median(const int64_t *samples, int count);
int64_t met_p90(const int64_t *samples, int count);
void met_register_line(const Exercise *ex, char *out, size_t cap);
void met_answer_line(const Exercise *ex, int64_t q, int64_t expected, int64_t value,
                     int64_t hit, char *out, size_t cap);
void met_inspect_line(const Exercise *ex, char *out, size_t cap);
void met_item_line(const Exercise *ex, char *out, size_t cap);
void met_rank_line(int64_t position, const RankRow *row, char *out, size_t cap);
void met_report_line(const Registry *reg, char *out, size_t cap);

#endif
