#ifndef SAFEGUARD_COMMON_H
#define SAFEGUARD_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define DOM_MAX_ID 16
#define DOM_MAX_FIELDS 4
#define DOM_MAX_TOKENS 5
#define DOM_KEY_MAX 12
#define DOM_LINE_MAX 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DUP,
    ST_RANGE
} StatusCode;

typedef struct {
    char key[16];
    char value[40];
} Field;

typedef struct {
    Field items[DOM_MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    char command[16];
    Fields fields;
} Parsed;

typedef struct Device {
    char dev_id[DOM_MAX_ID + 1];
    char dev_type[8];
    int64_t posture;
    int64_t sev_sum;
    int64_t threats;
    int64_t risk;
    int64_t blocked;
    int64_t seq;
} Device;

typedef struct {
    Device *items;
    size_t len;
    size_t cap;
} DeviceVec;

typedef struct {
    char dev_id[DOM_MAX_ID + 1];
    int had_prior;
    Device prior;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t len;
    size_t cap;
    int64_t replays;
} Journal;

typedef struct {
    Device *items;
    size_t len;
    size_t cap;
    int64_t enrolled;
    int64_t removed;
} Registry;

typedef struct {
    int64_t exposure;
    int64_t coverage;
    char verdict[8];
} ScanProfile;

typedef struct {
    int64_t count;
    int64_t blocked;
    int64_t threats;
    int64_t mean;
    int64_t median;
    int64_t max_risk;
    int64_t p90;
} MetricsReport;

typedef struct {
    int has_type;
    char type[8];
    int has_min;
    int64_t min_posture;
    int has_max;
    int64_t max_risk;
    int64_t k;
} RankQuery;

StatusCode lex_tokenize(const char *line, Parsed *out);
StatusCode lex_decode_id(const char *text, char *out);
StatusCode lex_decode_int(const char *text, int64_t *out);
StatusCode lex_check_shape(const Fields *fields, const char *const *allowed, int allowed_n,
                           const char *const *required, int required_n);
const char *lex_field(const Fields *fields, const char *key);
const char *status_name(StatusCode code);
void out_err(StatusCode code);

int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
bool dom_is_type(const char *dev_type);
void dom_recompute(Device *device);
Device dom_create(const char *dev_id, const char *dev_type, int64_t posture, int64_t seq);
void dom_apply_posture(Device *device, int64_t posture, int64_t seq);
void dom_apply_threat(Device *device, int64_t sev, int64_t seq);

StatusCode reg_add(Registry *reg, const Device *device);
Device *reg_get(Registry *reg, const char *dev_id);
bool reg_has(const Registry *reg, const char *dev_id);
bool reg_remove(Registry *reg, const char *dev_id);
void reg_restore(Registry *reg, const Device *device);
size_t reg_size(const Registry *reg);
int64_t reg_total_threats(const Registry *reg);
int64_t reg_blocked(const Registry *reg);
void reg_ordered(const Registry *reg, DeviceVec *out);
void reg_free(Registry *reg);
void vec_free(DeviceVec *vec);

StatusCode jrn_record(Journal *journal, const char *dev_id, const Device *prior, bool had_prior);
StatusCode jrn_rollback(Registry *reg, Journal *journal, int64_t *seq, const Fields *fields);
void jrn_free(Journal *journal);

StatusCode srch_parse_bounds(const Fields *fields, RankQuery *query);
void srch_rank(const DeviceVec *all, const RankQuery *query, DeviceVec *rows, int64_t *total);
void srch_render(const DeviceVec *rows, int64_t total);

void met_scan_profile(const Device *device, int64_t depth, ScanProfile *out);
void met_evaluate(const DeviceVec *all, MetricsReport *report);
void met_render(const MetricsReport *report);

void ops_enroll(Registry *reg, Journal *journal, int64_t *seq, const Fields *fields);
void ops_update(Registry *reg, Journal *journal, int64_t *seq, const Fields *fields);
void ops_threat(Registry *reg, Journal *journal, int64_t *seq, const Fields *fields);
void ops_scan(Registry *reg, const Fields *fields);

#endif
