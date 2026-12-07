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

#define MAX_NAME_LEN 32
#define SEV_MIN 1
#define SEV_MAX 10
#define DUR_MAX 1440
#define HIGH_SEV 8
#define MAX_ENTRIES 4096
#define MAX_HISTORY 1000
#define MAX_RANK 50
#define DEFAULT_RANK 5
#define MAX_TOKENS 12
#define MAX_FIELDS 8
#define MAX_KEY_LEN 16
#define MAX_VALUE_LEN 64
#define MAX_LINE_LEN 256
#define MAX_OUT_LINES 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DUP_ID,
    ST_LIMIT
} StatusCode;

typedef struct {
    char sid[MAX_NAME_LEN + 1];
    char patient[MAX_NAME_LEN + 1];
    char symptom[MAX_NAME_LEN + 1];
    int64_t severity;
    int64_t duration;
    int64_t rev;
} DomEntry;

typedef struct {
    char command[MAX_KEY_LEN];
    int nfields;
    char keys[MAX_FIELDS][MAX_KEY_LEN];
    char values[MAX_FIELDS][MAX_VALUE_LEN];
} LexParsed;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_LINE_LEN];
    int count;
} LineBuf;

typedef struct {
    DomEntry items[MAX_ENTRIES];
    int64_t seq[MAX_ENTRIES];
    int count;
    int64_t next_seq;
    int64_t c_log;
    int64_t c_update;
    int64_t c_remove;
    int64_t c_rollback;
} Registry;

typedef struct {
    char kind[8];
    char sid[MAX_NAME_LEN + 1];
    DomEntry prior;
    bool has_prior;
    int64_t seq;
} JournalFrame;

typedef struct {
    JournalFrame frames[MAX_HISTORY];
    int count;
    int64_t replayed;
} Journal;

typedef struct {
    bool has_patient;
    bool has_symptom;
    char patient[MAX_NAME_LEN + 1];
    char symptom[MAX_NAME_LEN + 1];
    int64_t min_sev;
    int64_t max_sev;
} SearchCriteria;

typedef struct {
    bool has_symptom;
    char symptom[MAX_NAME_LEN + 1];
    int64_t rank;
} RankOptions;

typedef struct {
    char patient[MAX_NAME_LEN + 1];
    int64_t avg_bp;
    int64_t count;
} RankRow;

typedef struct {
    bool valid;
    int64_t count;
    int64_t avg_bp;
    int64_t max_sev;
    int64_t total_dur;
    int64_t med_dur;
    int64_t p90_dur;
} ReportStats;

/* output formatter */
void out_init(LineBuf *buf);
void out_add(LineBuf *buf, const char *fmt, ...);

/* lexer */
StatusCode lex_parse_line(const char *line, LexParsed *parsed);
StatusCode lex_decode_name(const char *text, char *out);
StatusCode lex_decode_id(const char *text, char *out);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_field(const LexParsed *parsed, const char *key);
bool lex_has(const LexParsed *parsed, const char *key);
StatusCode lex_require(const LexParsed *parsed, const char *const *required, int nreq,
                       const char *const *optional, int nopt);

/* domain */
const char *dom_status_name(StatusCode code);
StatusCode dom_make_entry(const char *sid, const char *patient, const char *symptom,
                          int64_t severity, int64_t duration, DomEntry *out);
DomEntry dom_restore(const DomEntry *src);
void dom_render_entry(const DomEntry *entry, char *out, size_t cap);
bool dom_is_high(int64_t severity);

/* registry */
void reg_init(Registry *reg);
bool reg_has(const Registry *reg, const char *sid);
DomEntry *reg_find(Registry *reg, const char *sid);
const DomEntry *reg_find_c(const Registry *reg, const char *sid);
int64_t reg_seq(const Registry *reg, const char *sid);
int reg_size(const Registry *reg);
bool reg_full(const Registry *reg);
bool reg_add(Registry *reg, const DomEntry *entry, int64_t seq);
bool reg_replace(Registry *reg, const DomEntry *entry, int64_t seq);
bool reg_remove(Registry *reg, const char *sid);
int reg_all(const Registry *reg, DomEntry *out, int cap);

/* journal */
void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *kind, const char *sid,
                const DomEntry *prior, int64_t seq);
int jrn_size(const Journal *journal);
const char *jrn_peek(const Journal *journal);
int64_t jrn_rollback(Journal *journal, Registry *reg, int64_t count);

/* operations */
StatusCode ops_log(Registry *reg, Journal *journal, const LexParsed *parsed, LineBuf *out);
StatusCode ops_update(Registry *reg, Journal *journal, const LexParsed *parsed, LineBuf *out);
StatusCode ops_remove(Registry *reg, Journal *journal, const LexParsed *parsed, LineBuf *out);
StatusCode ops_rollback(Registry *reg, Journal *journal, const LexParsed *parsed, LineBuf *out);

/* search */
StatusCode srch_parse_filter(const LexParsed *parsed, SearchCriteria *criteria);
bool srch_match(const DomEntry *entry, const SearchCriteria *criteria);
int srch_filter(const Registry *reg, const SearchCriteria *criteria, DomEntry *out, int cap);
void srch_render_filter(const DomEntry *rows, int n, LineBuf *out);
StatusCode srch_parse_leaderboard(const LexParsed *parsed, RankOptions *options);
int srch_leaderboard(const Registry *reg, const RankOptions *options, RankRow *out, int cap);
void srch_render_leaderboard(const RankRow *rows, int n, LineBuf *out);

/* metrics */
int64_t met_percentile90(const int64_t *values, int n);
int64_t met_median(const int64_t *values, int n);
void met_rollup(const DomEntry *entries, int n, ReportStats *stats);
StatusCode met_parse_report(const LexParsed *parsed, char *key, size_t keycap,
                            char *value, size_t valcap);
void met_render_report(const char *key, const char *value, const ReportStats *stats, LineBuf *out);
const char *met_severity_band(int64_t avg_bp);
int64_t met_clamp_severity(int64_t value);

#endif
