#ifndef P304_COMMON_H
#define P304_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKENS 32
#define MAX_TOKEN 256
#define PAIR_CAP 32
#define TEXT_CAP 128
#define MAX_COUNT 1000000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_ALLOC
} StatusCode;

typedef struct {
    int64_t value;
    const char *error;
} DecodedInt;

typedef struct {
    char value[TEXT_CAP];
    const char *error;
} DecodedText;

typedef struct {
    char key[32];
    char value[TEXT_CAP];
} Pair;

typedef struct {
    Pair items[PAIR_CAP];
    int32_t count;
    const char *error;
} PairResult;

typedef struct {
    char file_id[8];
    char path[121];
    char lang[4];
    int64_t lines;
    int64_t indent;
    int64_t naming;
    int64_t unused;
    int64_t docs;
    int64_t score;
    char grade[2];
    char status[8];
    int64_t audits;
} FileRecord;

typedef struct {
    FileRecord *items;
    int64_t count;
} RegistryState;

typedef struct {
    FileRecord *items;
    int64_t count;
    int64_t capacity;
} Registry;

typedef struct {
    char label[16];
    RegistryState state;
} JournalFrame;

typedef struct {
    JournalFrame *frames;
    int64_t count;
    int64_t capacity;
    int64_t next;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char sort[8];
    char order[8];
    int64_t limit;
    int64_t min_score;
    int64_t max_score;
    bool has_id;
    bool has_path;
    bool has_lang;
    bool has_grade;
    bool has_status;
    char id[8];
    char path[121];
    char lang[4];
    char grade[2];
    char status[8];
} FilterSpec;

typedef struct {
    int64_t files;
    int64_t audited;
    int64_t clean;
    int64_t review;
    int64_t block;
    int64_t pending;
    int64_t avg;
    int64_t median;
    int64_t min;
    int64_t max;
} MetricsSummary;

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN]);
DecodedInt lex_decode_int(const char *token, int64_t low, int64_t high);
DecodedText lex_decode_id(const char *token);
DecodedText lex_decode_lang(const char *token);
DecodedText lex_decode_path(const char *token);
PairResult lex_parse_pairs(int token_count, char tokens[][MAX_TOKEN], int start);
bool lex_pair_has(const PairResult *parsed, const char *key);
const char *lex_pair_get(const PairResult *parsed, const char *key);
void lex_upper(char *dst, const char *src, size_t cap);
void lex_lower(char *dst, const char *src, size_t cap);

FileRecord dom_make_record(const char *id, const char *path, const char *lang, int64_t lines);
FileRecord dom_clone(const FileRecord *record);
const char *dom_grade_for(int64_t score);
const char *dom_status_for(int64_t score, int64_t indent, int64_t naming,
                           int64_t unused, int64_t docs);
void dom_apply_audit(FileRecord *record, const int64_t counts[4]);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const FileRecord *record);
FileRecord *reg_get(Registry *registry, const char *file_id);
int64_t reg_find(const Registry *registry, const char *file_id);
bool reg_remove(Registry *registry, const char *file_id);
int64_t reg_count(const Registry *registry);
int64_t reg_audited_count(const Registry *registry);
bool reg_capture(const Registry *registry, RegistryState *state);
bool reg_restore(Registry *registry, const RegistryState *state);
void reg_state_free(RegistryState *state);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_capture(Journal *journal, RegistryState state);
bool jrn_restore(const Journal *journal, const char *label, RegistryState *out);
int64_t jrn_size(const Journal *journal);

void ops_register(OperationEngine *engine, int token_count,
                  char tokens[][MAX_TOKEN], FILE *out);
void ops_audit(OperationEngine *engine, int token_count,
               char tokens[][MAX_TOKEN], FILE *out);
void ops_remove(OperationEngine *engine, int token_count,
                char tokens[][MAX_TOKEN], FILE *out);
void ops_rollback(OperationEngine *engine, int token_count,
                  char tokens[][MAX_TOKEN], FILE *out);

FilterSpec srch_parse_filter(int token_count, char tokens[][MAX_TOKEN],
                             int start, const char **error);
void srch_filter(const Registry *registry, int token_count,
                 char tokens[][MAX_TOKEN], FILE *out);
void srch_leaderboard(const Registry *registry, int token_count,
                      char tokens[][MAX_TOKEN], FILE *out);

void met_summarize(const Registry *registry, MetricsSummary *summary);
void met_report(const Registry *registry, int token_count,
                char tokens[][MAX_TOKEN], FILE *out);

#endif
