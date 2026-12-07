#ifndef SECURITYSHIELD_COMMON_H
#define SECURITYSHIELD_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKEN 64
#define MAX_TOKENS 16
#define MAX_OPTIONS 8
#define MAX_OPTION_KEY 16
#define MAX_OPTION_VALUE 32
#define MAX_LINE 4096
#define MAX_SCORE 1000
#define QUARANTINE_RISK 60

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char id[17];
    char kind[16];
    char status[12];
    int64_t score;
    int64_t risk;
    int64_t scans;
} Device;

typedef struct {
    char key[MAX_OPTION_KEY];
    char value[MAX_OPTION_VALUE];
} Option;

typedef struct {
    Option items[MAX_OPTIONS];
    int count;
} OptionList;

typedef struct {
    int64_t active;
    int64_t quarantined;
    int64_t offline;
} StatusCounts;

typedef struct {
    Device *items;
    int count;
    int capacity;
} Registry;

typedef struct {
    char op[12];
    char id[17];
    bool has_previous;
    Device previous;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    int count;
    int capacity;
} Journal;

typedef struct {
    bool has_kind;
    bool has_status;
    char kind[16];
    char status[12];
    int64_t min_score;
    int64_t max_score;
    char sort_key[8];
    char order[8];
    int64_t limit;
} FilterSpec;

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
StatusCode lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *out);
StatusCode lex_options(char tokens[][MAX_TOKEN], int count, OptionList *list);
const Option *lex_option(const OptionList *list, const char *key);

const char *dom_validate_id(const char *token);
const char *dom_validate_kind(const char *token);
const char *dom_validate_status(const char *token);
const char *dom_parse_score(const char *token, int64_t *out);
Device dom_build(const char *id, const char *kind, int64_t score);

bool reg_init(Registry *registry);
void reg_free(Registry *registry);
int reg_size(const Registry *registry);
Device *reg_find(Registry *registry, const char *id);
bool reg_add(Registry *registry, const Device *device);
bool reg_replace(Registry *registry, const Device *device);
bool reg_remove(Registry *registry, const char *id);
bool reg_restore(Registry *registry, const Device *device);
StatusCounts reg_status_counts(const Registry *registry);

bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_size(const Journal *journal);
bool jrn_record(Journal *journal, const char *op, const char *id,
                const Device *previous);
bool jrn_pop(Journal *journal, JournalEntry *out);

const char *ops_register(Registry *registry, Journal *journal,
                         char tokens[][MAX_TOKEN], int count);
const char *ops_update(Registry *registry, Journal *journal,
                       char tokens[][MAX_TOKEN], int count);
const char *ops_remove(Registry *registry, Journal *journal,
                       char tokens[][MAX_TOKEN], int count);
const char *ops_scan(Registry *registry, Journal *journal,
                     char tokens[][MAX_TOKEN], int count);
const char *ops_rollback(Registry *registry, Journal *journal,
                         char tokens[][MAX_TOKEN], int count);

const char *srch_handle(Registry *registry, char tokens[][MAX_TOKEN], int count);
const char *met_handle(Registry *registry, char tokens[][MAX_TOKEN], int count);

#endif
