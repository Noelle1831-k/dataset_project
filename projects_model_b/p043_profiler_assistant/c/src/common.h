#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define LEX_MAX_LINE 2048
#define LEX_MAX_TOKENS 16
#define LEX_MAX_TOKEN 512
#define OUT_MAX_LINES 128
#define OUT_LINE_SIZE 1024

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY
} StatusCode;

typedef enum {
    VERB_REGISTER, VERB_UPDATE, VERB_REMOVE, VERB_ROLLBACK,
    VERB_FILTER, VERB_LEADERBOARD, VERB_REPORT, VERB_EXIT, VERB_QUIT
} Verb;

typedef enum { PARSE_BLANK, PARSE_VALID, PARSE_INVALID } ParseKind;

typedef struct {
    Verb verb;
    bool has_id;
    char id[17];
    char field[8];
    char metric[8];
    char sort[8];
    int64_t cpu;
    int64_t mem;
    int64_t io;
    int64_t calls;
    int64_t value;
    int64_t minv;
    int64_t maxv;
    int64_t top;
    int64_t steps;
} Request;

typedef struct {
    char id[17];
    int64_t cpu;
    int64_t mem;
    int64_t io;
    int64_t calls;
} Profile;

typedef struct {
    Profile *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    bool is_register;
    char id[17];
    Profile before;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_SIZE];
    int count;
} Output;

ParseKind lex_parse(const char *raw, Request *request, const char **error);
bool met_add(Output *out, const char *format, ...);

int64_t dom_total(const Profile *profile);
int64_t dom_hotspot(const Profile *profile);
int64_t dom_metric(const Profile *profile, const char *name);
Profile dom_make(const Request *request);
Profile dom_with_metric(const Profile *profile, const char *name, int64_t value);

int reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_register(Registry *registry, const Profile *profile);
bool reg_force_insert(Registry *registry, const Profile *profile);
void reg_force_remove(Registry *registry, const char *id);
Profile *reg_get(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id, Profile *removed);
bool reg_replace(Registry *registry, const Profile *profile);
size_t reg_count(const Registry *registry);
Profile *reg_sorted(const Registry *registry, size_t *count);

int jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record_register(Journal *journal, const char *id);
bool jrn_record_update(Journal *journal, const Profile *before);
bool jrn_record_remove(Journal *journal, const Profile *before);
int jrn_undo(Journal *journal, Registry *registry, int steps);
size_t jrn_remaining(const Journal *journal);

void ops_register(const Request *request, Registry *registry, Journal *journal, Output *out);
void ops_update(const Request *request, Registry *registry, Journal *journal, Output *out);
void ops_remove(const Request *request, Registry *registry, Journal *journal, Output *out);
void ops_rollback(const Request *request, Registry *registry, Journal *journal, Output *out);

void srch_filter(const Registry *registry, const Request *request, Output *out);
void srch_leaderboard(const Registry *registry, const Request *request, Output *out);

void met_profile_report(const Profile *profile, const Registry *registry, Output *out);
void met_aggregate_report(const Registry *registry, Output *out);
