#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_FILES 256
#define MAX_ISSUES 1024
#define MAX_ARGS 10
#define ID_LEN 17
#define RULE_LEN 17
typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY,
    ST_SYNTAX, ST_DUP, ST_RANGE, ST_REVISION, ST_FULL, ST_COMMAND
} StatusCode;
typedef struct { char id[ID_LEN]; char lang[5]; int64_t loc; } FileRec;
typedef struct { char id[ID_LEN]; char file_id[ID_LEN]; char rule[RULE_LEN]; char severity[10]; int64_t line; } IssueRec;
typedef struct { int nfiles; FileRec files[MAX_FILES]; int nissues; IssueRec issues[MAX_ISSUES]; } Registry;
typedef struct { int64_t revision; Registry **snaps; int count; int capacity; } Journal;
typedef struct { char command[32]; int count; char keys[MAX_ARGS][24]; char vals[MAX_ARGS][64]; } Args;
typedef struct { int64_t risk; int open; char file_id[ID_LEN]; } RankRow;
typedef struct { int64_t files, issues, risk, median, p90, critical, rev; } Summary;
typedef struct { Registry registry; Journal journal; } OperationEngine;

StatusCode lex_parse(const char *line, Args *args);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_get(const Args *args, const char *key);
bool lex_has(const Args *args, const char *key);
StatusCode lex_only(const Args *args, const char *const allowed[]);
const char *st_code_name(StatusCode status);
bool lex_id(const char *value);
bool lex_rule(const char *value);

int dom_weight(const char *severity);
StatusCode dom_file(const char *id, const char *lang, const char *loc, FileRec *out);
StatusCode dom_issue(const char *id, const char *file_id, const char *rule, const char *severity,
                     const char *line, int64_t file_loc, IssueRec *out);
StatusCode dom_severity(const char *value);
StatusCode dom_line(const char *value, int64_t file_loc, int64_t *out);

StatusCode reg_add_file(Registry *registry, const FileRec *record);
StatusCode reg_add_issue(Registry *registry, const IssueRec *record);
FileRec *reg_file(Registry *registry, const char *id);
IssueRec *reg_issue(Registry *registry, const char *id);
StatusCode reg_drop_issue(Registry *registry, const char *id);
void reg_copy(Registry *dest, const Registry *source);

StatusCode jrn_init(Journal *journal);
StatusCode jrn_commit(Journal *journal, const Registry *registry);
StatusCode jrn_restore(Journal *journal, int64_t target, Registry *out);
bool jrn_available(const Journal *journal, int64_t target);
void jrn_free(Journal *journal);

StatusCode srch_filter(const Registry *registry, const Args *args, IssueRec *out, int *count);
StatusCode srch_rank(const Registry *registry, int64_t top, RankRow *rows, int *count);

int64_t met_median(int64_t *vals, int count);
int64_t met_percentile90(int64_t *vals, int count);
void met_summary(const Registry *registry, int64_t revision, Summary *summary);
void met_render(const Summary *summary);
void met_inspect(const IssueRec *record);

StatusCode ops_register(OperationEngine *engine, const Args *args);
StatusCode ops_raise(OperationEngine *engine, const Args *args);
StatusCode ops_amend(OperationEngine *engine, const Args *args);
StatusCode ops_remove(OperationEngine *engine, const Args *args);
StatusCode ops_rollback(OperationEngine *engine, const Args *args);
