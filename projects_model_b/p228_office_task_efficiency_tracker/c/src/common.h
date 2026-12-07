#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_ID 16
#define LEX_TOKEN_MAX 128
#define LEX_FIELDS_MAX 8
#define LEX_LINE_MAX 1024
#define REG_CAP 4096
#define JRN_CAP 4096
#define CAT_COUNT 5
#define OUT_LINE_MAX 640
#define WORD_MAX 8

#define DOM_FOCUS_DEFAULT 8000
#define DOM_TIME_CAP 15000
#define DOM_SCORE_CAP 10000
#define DOM_LATE_STEP 500
#define DOM_ALERT_FLOOR 4000
#define DOM_MAX_INT 100000
#define DOM_LOG_MAX_MIN 14400
#define SRCH_LIMIT_MAX 4096

#define JRN_ADD 0
#define JRN_LOG 1
#define JRN_DONE 2
#define JRN_REMOVE 3

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_RANGE,
    ST_NOT_FOUND,
    ST_DUP,
    ST_STATE,
    ST_EMPTY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[LEX_TOKEN_MAX];
    char value[LEX_TOKEN_MAX];
} LexField;

typedef struct {
    char name[LEX_TOKEN_MAX];
    LexField fields[LEX_FIELDS_MAX];
    int nfields;
} LexCommand;

typedef struct {
    char tid[LEX_MAX_ID + 1];
    char cat[WORD_MAX];
    int64_t est;
    int64_t due;
    int64_t spent;
    int64_t weighted;
    int64_t logs;
    bool done;
    int64_t done_at;
} DomTask;

typedef struct {
    DomTask items[REG_CAP];
    int count;
    int64_t inserted;
    int64_t removed;
    int64_t completed;
} Registry;

typedef struct {
    int kind;
    char tid[LEX_MAX_ID + 1];
    DomTask snapshot;
    int64_t previous;
} JrnRecord;

typedef struct {
    JrnRecord records[JRN_CAP];
    int count;
    int64_t now;
    int64_t replays;
} Journal;

typedef struct {
    DomTask *pool;
    int matched;
    int shown;
} SrchView;

/* lexer */
StatusCode lex_split(const char *line, LexCommand *cmd);
const char *lex_field(const LexCommand *cmd, const char *key);
StatusCode lex_require(const LexCommand *cmd, const char *key, const char **out);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_require_int(const LexCommand *cmd, const char *key, int64_t low,
                           int64_t high, int64_t *out);
StatusCode lex_optional_int(const LexCommand *cmd, const char *key, int64_t low,
                            int64_t high, int64_t fallback, int64_t *out);
StatusCode lex_reject_unknown(const LexCommand *cmd, const char *const *allowed,
                              int nallowed);
bool lex_is_valid_id(const char *text);
void lex_upper(char *text);

/* domain */
const char *dom_status_name(StatusCode code);
extern const char *const DOM_CATEGORIES[CAT_COUNT];
void dom_init(DomTask *task, const char *tid, const char *cat, int64_t est,
              int64_t due);
void dom_add_time(DomTask *task, int64_t minutes, int64_t focus);
int64_t dom_focus_avg(const DomTask *task);
int64_t dom_time_bps(const DomTask *task);
int64_t dom_due_bps(const DomTask *task);
int64_t dom_score(const DomTask *task);
StatusCode dom_category(const char *text, char out[WORD_MAX]);
bool dom_alert(const DomTask *task, char *out, size_t cap);

/* registry */
void reg_init(Registry *reg);
bool reg_is_full(const Registry *reg);
int reg_index(const Registry *reg, const char *tid);
DomTask *reg_get(Registry *reg, const char *tid);
bool reg_has(const Registry *reg, const char *tid);
StatusCode reg_add(Registry *reg, const DomTask *task);
bool reg_remove(Registry *reg, const char *tid);
void reg_restore(Registry *reg, const char *tid, const DomTask *snapshot);

/* journal */
void jrn_init(Journal *journal);
bool jrn_is_full(const Journal *journal);
int jrn_size(const Journal *journal);
int64_t jrn_push(Journal *journal, int kind, const char *tid,
                 const DomTask *snapshot);
int64_t jrn_rollback(Journal *journal, Registry *reg, int64_t steps);

/* ops */
StatusCode ops_add(Registry *reg, Journal *journal, const LexCommand *cmd);
StatusCode ops_log(Registry *reg, Journal *journal, const LexCommand *cmd);
StatusCode ops_done(Registry *reg, Journal *journal, const LexCommand *cmd);
StatusCode ops_remove(Registry *reg, Journal *journal, const LexCommand *cmd);
StatusCode ops_rollback(Registry *reg, Journal *journal, const LexCommand *cmd);

/* search */
StatusCode srch_select(const Registry *reg, const LexCommand *cmd, DomTask *pool,
                       SrchView *view);
StatusCode srch_filter(const Registry *reg, const LexCommand *cmd, DomTask *pool);
int srch_scan_range(const Registry *reg, int64_t low, int64_t high);

/* metrics */
void met_format_task(const DomTask *task, char *out, size_t cap);
int64_t met_mean(const int64_t *values, int n);
int64_t met_median(const int64_t *sorted, int n);
int64_t met_percentile(const int64_t *sorted, int n, int percent);
int64_t met_utilization(int64_t planned, int64_t spent);
StatusCode met_report(const Registry *reg, const LexCommand *cmd);

#endif
