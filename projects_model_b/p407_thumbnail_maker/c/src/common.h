#ifndef THUMBNAIL_COMMON_H
#define THUMBNAIL_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKENS 64
#define TOKEN_CAP 64
#define LINE_CAP 256
#define DIM_MIN 64
#define DIM_MAX 4096
#define MAX_ENTITIES 256
#define HASH_MOD 1000000007LL

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_LIMIT,
    ST_STATE
} StatusCode;

typedef char TokenRow[TOKEN_CAP];
typedef char OutputLine[LINE_CAP];

typedef struct {
    char ident[17];
    int width;
    int height;
    char title[25];
    char style[8];
    char filter_name[8];
    char state[8];
    int revision;
    int renders;
    int score;
    int64_t checksum;
} Entity;

typedef struct {
    Entity items[MAX_ENTITIES];
    int count;
} Registry;

typedef struct {
    bool ok;
    int count;
    TokenRow tokens[MAX_TOKENS];
} LexLine;

typedef struct {
    bool ok;
    TokenRow key;
    TokenRow value;
} KeyValue;

typedef struct {
    char label[16];
    Registry snapshot;
} JournalRecord;

typedef struct {
    JournalRecord *records;
    int count;
    int capacity;
} JournalLog;

LexLine lex_split_line(const char *line);
bool lex_parse_int(const char *token, int64_t *out);
bool lex_in_range(int64_t value, int64_t low, int64_t high);
KeyValue lex_parse_key_value(const char *token);
bool lex_valid_identifier(const char *token);
bool lex_valid_title(const char *token);
const char *status_text(StatusCode status);

Entity dom_build_entity(const char *ident, int width, int height,
                        const char *title, const char *style,
                        const char *filter_name);
int64_t dom_score_for(int width, int height, const char *title,
                      const char *style, const char *filter_name);
int64_t dom_checksum_for(const Entity *entity);
void dom_apply_render(Entity *entity);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
int reg_ready_count(const Registry *reg);
Entity *reg_find(Registry *reg, const char *ident);
const Entity *reg_find_const(const Registry *reg, const char *ident);
bool reg_has(const Registry *reg, const char *ident);
bool reg_add(Registry *reg, const Entity *entity);
bool reg_remove(Registry *reg, const char *ident);
int reg_ordered(const Registry *reg, Entity *out, int capacity);
void reg_snapshot(const Registry *reg, Registry *out);
void reg_restore(Registry *reg, const Registry *snapshot);

StatusCode ops_create(Registry *reg, const TokenRow *args, int n,
                      char *out, size_t cap);
StatusCode ops_update(Registry *reg, const TokenRow *args, int n,
                      char *out, size_t cap);
StatusCode ops_remove(Registry *reg, const TokenRow *args, int n,
                      char *out, size_t cap);
StatusCode ops_render(Registry *reg, const TokenRow *args, int n,
                      char *out, size_t cap);

bool jrn_init(JournalLog *journal, const Registry *initial);
void jrn_free(JournalLog *journal);
int jrn_history(const JournalLog *journal);
bool jrn_record(JournalLog *journal, const char *label, const Registry *registry);
StatusCode jrn_rollback(JournalLog *journal, Registry *registry, int steps,
                        int *remaining);

StatusCode srch_filter(const Registry *reg, const TokenRow *args, int n,
                       OutputLine *lines, int max_lines, int *line_count);
StatusCode srch_leaderboard(const Registry *reg, const TokenRow *args, int n,
                            OutputLine *lines, int max_lines, int *line_count);

void met_item_line(const Entity *entity, char *out, size_t cap);
void met_project_line(const Entity *entity, char *out, size_t cap);
bool met_summary_line(const Registry *reg, char *out, size_t cap);

#endif
