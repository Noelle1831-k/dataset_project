#ifndef VACATION_COMMON_H
#define VACATION_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_EMPLOYEES 128
#define MAX_REQUESTS 512
#define MAX_JOURNAL 24
#define MAX_ARGS 16
#define MAX_TOKEN 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_NOT_FOUND,
    ST_DUP,
    ST_BALANCE,
    ST_STATE,
    ST_OVERLAP,
    ST_EMPTY,
    ST_LIMIT,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char emp[17];
    char name[21];
    char dept[9];
    int64_t balance;
    int64_t used;
} Employee;

typedef struct {
    char req[17];
    char emp[17];
    int64_t start;
    int64_t start_ord;
    int64_t days;
    char reason[21];
    char status[12];
    char manager[17];
    char note[21];
} Request;

typedef struct {
    Employee employees[MAX_EMPLOYEES];
    size_t employee_count;
    Request requests[MAX_REQUESTS];
    size_t request_count;
} Registry;

typedef struct {
    Registry snapshots[MAX_JOURNAL];
    size_t count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    bool blank;
    char command[16];
    char raw[MAX_ARGS][MAX_TOKEN + 1];
    int raw_count;
} Tokens;

typedef struct {
    char keys[MAX_ARGS][16];
    char values[MAX_ARGS][MAX_TOKEN + 1];
    int count;
} Args;

const char *st_code(StatusCode status);
StatusCode lex_tokenize(const char *line, Tokens *tokens);
StatusCode lex_parse_args(const Tokens *tokens, Args *args);
StatusCode lex_require(const Args *args, const char *const *required, size_t required_count,
                       const char *const *optional, size_t optional_count);
const char *arg_get(const Args *args, const char *key);
StatusCode lex_i64(const char *text, int64_t low, int64_t high, int64_t *value);
bool lex_valid_text(const char *text, size_t maximum);
StatusCode lex_text(const char *text, size_t maximum, char *output);
StatusCode lex_parse_date(const char *text, int64_t *ordinal);

StatusCode dom_build_employee(const char *emp, const char *name, const char *dept,
                              int64_t balance, Employee *employee);
StatusCode dom_build_request(const char *req, const char *emp, const char *start,
                             int64_t days, const char *reason, Request *request);
StatusCode dom_status(const char *value, char *status);
StatusCode dom_decision(const char *value, const char **status);
int64_t dom_request_end(const Request *request);
int64_t dom_capacity(const Employee *employee);

StatusCode reg_add_employee(Registry *registry, const Employee *employee);
StatusCode reg_add_request(Registry *registry, const Request *request);
Employee *reg_find_employee(Registry *registry, const char *emp);
Request *reg_find_request(Registry *registry, const char *req);
void reg_counts(const Registry *registry, int64_t counts[4]);

void jrn_record(Journal *journal, const Registry *registry);
size_t jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int64_t steps, Registry *registry);

StatusCode ops_register(Engine *engine, const Args *args);
StatusCode ops_request(Engine *engine, const Args *args);
StatusCode ops_decide(Engine *engine, const Args *args);
StatusCode ops_cancel(Engine *engine, const Args *args);
StatusCode ops_rollback(Engine *engine, const Args *args);

StatusCode srch_filter(const Registry *registry, const Args *args);

int64_t met_basis(int64_t used, int64_t capacity);
StatusCode met_report(const Registry *registry, const Args *args);

#endif
