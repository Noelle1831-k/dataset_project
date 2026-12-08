#ifndef COVERAGE_COMMON_H
#define COVERAGE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define REG_CAPACITY 2048
#define JOURNAL_CAPACITY 10000
#define TOKEN_CAPACITY 16
#define TOKEN_LENGTH 128
#define ID_LENGTH 33
#define PATH_LENGTH 81
#define HEAT_LENGTH 12
#define MAX_TOTAL 1000000LL
#define BPS_SCALE 10000LL

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_RANGE,
    ST_SYNTAX,
    ST_CMD
} StatusCode;

typedef struct {
    char file_id[ID_LENGTH];
    char path[PATH_LENGTH];
    int64_t total;
    int64_t covered;
    int64_t bps;
    char heat[HEAT_LENGTH];
} FileRecord;

typedef struct {
    FileRecord records[REG_CAPACITY];
    int count;
} Registry;

typedef enum { OP_REGISTER = 1, OP_UPDATE = 2, OP_REMOVE = 3 } OpKind;

typedef struct {
    OpKind kind;
    char file_id[ID_LENGTH];
    FileRecord before;
    bool has_before;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_CAPACITY];
    int depth;
} JournalLog;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} OpsContext;

typedef struct {
    int count;
    char items[TOKEN_CAPACITY][TOKEN_LENGTH];
} TokenList;

typedef struct {
    int64_t files;
    int64_t lines;
    int64_t covered;
    int64_t coverage_bps;
    int64_t mean_bps;
    int64_t median_bps;
    int64_t p90_bps;
    int64_t critical;
    int64_t low;
    int64_t moderate;
    int64_t high;
} CoverageSummary;

static inline void text_copy(char *destination, size_t capacity, const char *source) {
    size_t length = strlen(source);
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(destination, source, length);
    destination[length] = '\0';
}

void lex_tokenize(const char *line, TokenList *tokens);
bool lex_valid_identifier(const char *text);
bool lex_valid_path(const char *text);
bool lex_parse_uint(const char *text, int64_t low, int64_t high, int64_t *value);
void lex_command(const TokenList *tokens, char *output, size_t capacity);

int64_t dom_coverage_bps(int64_t covered, int64_t total);
const char *dom_heat_for(int64_t bps);
bool dom_build_record(const char *file_id, const char *path, int64_t total,
                      int64_t covered, FileRecord *record);
bool dom_replace_measurements(const FileRecord *record, int64_t total,
                              int64_t covered, FileRecord *updated);
bool dom_is_valid_record(const FileRecord *record);

void reg_init(Registry *registry);
int reg_find_index(const Registry *registry, const char *file_id);
const FileRecord *reg_get(const Registry *registry, const char *file_id);
bool reg_add(Registry *registry, const FileRecord *record);
bool reg_update(Registry *registry, const FileRecord *record);
bool reg_remove(Registry *registry, const char *file_id);
int reg_snapshot(const Registry *registry, FileRecord *output, int capacity);
void reg_line_totals(const Registry *registry, int64_t *total, int64_t *covered);

void jrn_init(JournalLog *journal);
bool jrn_record(JournalLog *journal, OpKind kind, const char *file_id,
                const FileRecord *before, bool has_before);
int jrn_depth(const JournalLog *journal);
int jrn_undo(JournalLog *journal, Registry *registry, int count);

StatusCode ops_register(OpsContext *context, const TokenList *tokens, FILE *out);
StatusCode ops_update(OpsContext *context, const TokenList *tokens, FILE *out);
StatusCode ops_remove(OpsContext *context, const TokenList *tokens, FILE *out);
StatusCode ops_rollback(OpsContext *context, const TokenList *tokens, FILE *out);

int srch_filter(const FileRecord *records, int count, int64_t minimum, int64_t maximum,
                FileRecord *output, int capacity);
int srch_risk_order(const FileRecord *records, int count, FileRecord *output, int capacity);
int srch_top_k(const FileRecord *records, int count, int k, FileRecord *output, int capacity);
void srch_print_filter(FILE *out, const FileRecord *records, int count);
void srch_print_leaderboard(FILE *out, const FileRecord *records, int count);

void met_summarize(const FileRecord *records, int count, CoverageSummary *summary);
void met_print_report(FILE *out, const CoverageSummary *summary);

#endif
