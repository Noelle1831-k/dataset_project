#ifndef FAMILY_HEALTH_COMMON_H
#define FAMILY_HEALTH_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_MEMBERS 256
#define MAX_APPOINTMENTS 256
#define MAX_JOURNAL 512
#define TOKEN_COUNT 16
#define TOKEN_CAP 160
#define ARG_COUNT 16
#define ARG_KEY_CAP 24
#define ARG_VALUE_CAP 128

#define ROLE_ADULT 0
#define ROLE_CHILD 1
#define ROLE_SENIOR 2

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY,
    ST_FULL,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char id[17];
    char name[25];
    int age;
    int role;
    int64_t weight10;
    int height_cm;
    int64_t goal;
    int bp_sys;
    int bp_dia;
    int steps;
    int logs;
} Member;

typedef struct {
    int seq;
    char member_id[17];
    char kind[8];
    int day;
    char title[25];
} Appointment;

typedef struct {
    Member members[MAX_MEMBERS];
    int member_count;
    Appointment appointments[MAX_APPOINTMENTS];
    int appointment_count;
    int next_appointment;
} Snapshot;

typedef struct {
    Member members[MAX_MEMBERS];
    int member_count;
    Appointment appointments[MAX_APPOINTMENTS];
    int appointment_count;
    int next_appointment;
} Registry;

typedef struct {
    Snapshot *entries[MAX_JOURNAL];
    char labels[MAX_JOURNAL][16];
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char text[TOKEN_CAP];
} LexToken;

typedef struct {
    LexToken items[TOKEN_COUNT];
    int count;
} LexTokens;

typedef struct {
    char keys[ARG_COUNT][ARG_KEY_CAP];
    char values[ARG_COUNT][ARG_VALUE_CAP];
    int count;
} ArgList;

bool lex_tokenize(const char *line, LexTokens *tokens);
bool lex_decode(const LexTokens *tokens, ArgList *args);
const char *lex_get(const ArgList *args, const char *key);
bool lex_has(const ArgList *args, const char *key);
bool lex_exact(const ArgList *args, const char *const *required,
               const char *const *optional);
bool lex_parse_int(const char *text, int low, int high, int *value);
bool lex_parse_decimal10(const char *text, int low, int high, int64_t *value);
bool lex_valid_id(const char *text);
bool lex_valid_name(const char *text);

int dom_role_from_text(const char *text);
const char *dom_role_name(int role);
bool dom_profile_valid(const Member *member);

void reg_init(Registry *registry);
Member *reg_find(Registry *registry, const char *id);
bool reg_add(Registry *registry, const Member *member);
bool reg_remove(Registry *registry, const char *id);
int reg_copy_members(const Registry *registry, Member *out, int capacity);
int reg_appointments_for(const Registry *registry, const char *member_id,
                         Appointment *out, int capacity);
Appointment reg_schedule(Registry *registry, const char *member_id,
                         const char *kind, int day, const char *title);
void reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);
int reg_member_count(const Registry *registry);

void jrn_init(Journal *journal);
bool jrn_record(Journal *journal, const char *label, const Snapshot *snapshot);
bool jrn_undo(Journal *journal, int steps, char label[16], Snapshot **snapshot);
int jrn_depth(const Journal *journal);
void jrn_free(Journal *journal);

void ops_register(OperationEngine *engine, const ArgList *args, char *out, size_t cap);
void ops_update(OperationEngine *engine, const ArgList *args, char *out, size_t cap);
void ops_remove(OperationEngine *engine, const ArgList *args, char *out, size_t cap);
void ops_log(OperationEngine *engine, const ArgList *args, char *out, size_t cap);
void ops_schedule(OperationEngine *engine, const ArgList *args, char *out, size_t cap);
void ops_rollback(OperationEngine *engine, const ArgList *args, char *out, size_t cap);

int64_t met_bmi(const Member *member);
int met_score(const Member *member);
int64_t met_value(const Member *member, const char *metric);
void met_format_tenths(int64_t value, char *out, size_t cap);
void met_rank_line(int position, const Member *member, const char *metric,
                   char *out, size_t cap);
void met_member_report(const Member *member, int appointments, int next_day,
                       char *out, size_t cap);
void met_summary(const Member *members, int count, char *out, size_t cap);

int srch_filter(const Member *members, int count, int role, int minimum,
                int maximum, Member *out, int capacity);
int srch_leaderboard(const Member *members, int count, const char *metric,
                     int top, Member *out, int capacity);
int srch_next_day(const Registry *registry, const char *member_id);

#endif
