#ifndef SECURITYWATCHER_COMMON_H
#define SECURITYWATCHER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define SW_MAX_TOKEN 64
#define SW_MAX_TOKENS 24
#define SW_MAX_FIELDS 16
#define SW_MAX_ENTITIES 1024
#define SW_MAX_JOURNAL 4096
#define SW_MAX_ID 20
#define SW_MAX_NAME 28
#define SW_HIGH_RISK 75

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char text[SW_MAX_TOKEN];
} Token;

typedef struct {
    Token items[SW_MAX_TOKENS];
    int count;
} TokenList;

typedef struct {
    char key[24];
    char value[48];
} Field;

typedef struct {
    Field items[SW_MAX_FIELDS];
    int count;
} FieldList;

typedef struct {
    char id[24];
    char name[32];
    char kind[8];
    int risk;
    char status[12];
    int seq;
} Entity;

typedef struct {
    Entity items[SW_MAX_ENTITIES];
    int count;
    int next_seq;
} Registry;

typedef struct {
    char id[24];
    bool had_before;
    Entity before;
} JournalRecord;

typedef struct {
    JournalRecord records[SW_MAX_JOURNAL];
    int count;
} JournalLog;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} OperationEngine;

typedef struct {
    bool has_status;
    char status[12];
    bool has_kind;
    char kind[8];
    int min_risk;
    int max_risk;
    int sort_mode;
    bool descending;
    bool has_limit;
    int limit;
} SearchSpec;

typedef struct {
    int64_t total;
    int64_t active;
    int64_t quarantined;
    int64_t removed;
    int64_t alerts;
    int64_t avg_bp;
    int64_t median_bp;
    int64_t p90;
    int64_t health;
} Summary;

StatusCode lex_split_line(const char *line, TokenList *tokens,
                          const char **error);
StatusCode lex_parse_fields(const TokenList *tokens, int start,
                            FieldList *fields, const char *const allowed[],
                            size_t allowed_count, const char **error);
const char *lex_field(const FieldList *fields, const char *key);
StatusCode lex_parse_integer(const char *text, int low, int high, int *value,
                             const char **error);
StatusCode lex_parse_choice(const char *text, const char *const choices[],
                            size_t choice_count, const char **error);

bool dom_valid_token(const char *text, size_t limit);
StatusCode dom_make_entity(const char *id, const char *name, const char *kind,
                           int risk, int seq, Entity *out, const char **error);
void dom_clone_entity(Entity *out, const Entity *source);
bool dom_is_alert(const Entity *entity);

void reg_init(Registry *registry);
int reg_take_seq(Registry *registry);
bool reg_add(Registry *registry, const Entity *entity);
bool reg_put(Registry *registry, const Entity *entity);
bool reg_remove(Registry *registry, const char *id);
Entity *reg_get(Registry *registry, const char *id);
int reg_count_status(const Registry *registry, const char *status);

void jrn_init(JournalLog *journal);
bool jrn_record_register(JournalLog *journal, const char *id);
bool jrn_record_mutation(JournalLog *journal, const Entity *entity);
int jrn_size(const JournalLog *journal);
StatusCode jrn_replay(JournalLog *journal, Registry *registry, int count,
                      int *restored, const char **error);

StatusCode ops_register(OperationEngine *engine, const FieldList *fields,
                        char *line, size_t capacity, const char **error);
StatusCode ops_update(OperationEngine *engine, const FieldList *fields,
                      char *line, size_t capacity, const char **error);
StatusCode ops_quarantine(OperationEngine *engine, const FieldList *fields,
                          char *line, size_t capacity, const char **error);
StatusCode ops_rollback(OperationEngine *engine, const FieldList *fields,
                        char *line, size_t capacity, const char **error);

StatusCode srch_parse_filters(const FieldList *fields, SearchSpec *spec,
                              const char **error);
int srch_select(Registry *registry, const SearchSpec *spec, Entity *output,
                int capacity);

Summary met_collect(const Entity *entities, int count);
void met_format_report(const Summary *summary, char *line, size_t capacity);
void met_print_rows(const Entity *entities, int count);

#endif
