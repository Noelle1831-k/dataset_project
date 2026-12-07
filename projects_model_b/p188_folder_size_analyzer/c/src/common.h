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

#define MAX_ID 40
#define MAX_FOLDERS 256
#define MAX_JOURNAL 2048
#define MAX_ARGS 6
#define MAX_LINE 1024
#define MAX_COMMAND 32
#define MAX_VALUE 64
#define ALERT_BYTES 1048576LL
#define MAX_DEPTH 32

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_CYCLE,
    ST_CAPACITY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char fid[MAX_ID + 1];
    char parent[MAX_ID + 1];
    int64_t size;
    int64_t files;
} Folder;

typedef struct {
    char key[16];
    char value[MAX_VALUE];
} Arg;

typedef struct {
    char command[MAX_COMMAND];
    Arg args[MAX_ARGS];
    int argc;
    StatusCode status;
} LineScan;

typedef struct {
    Folder items[MAX_FOLDERS];
    int count;
} Registry;

typedef struct {
    int kind;
    Folder folder;
    int64_t old_size;
    int64_t old_files;
} JournalRecord;

typedef struct {
    JournalRecord records[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    int64_t rank;
    Folder folder;
    int64_t share;
} Ranked;

typedef struct {
    int64_t count;
    int64_t total_bytes;
    int64_t total_files;
    int64_t mean;
    int64_t median;
    int64_t max_bytes;
    int64_t big;
    char max_id[MAX_ID + 1];
} Report;

const char *lex_status_text(StatusCode status);
void lex_scan_line(const char *line, LineScan *scan);
const Arg *lex_arg(const LineScan *scan, const char *key);
const char *lex_arg_or(const LineScan *scan, const char *key, const char *fallback);
int lex_valid_id(const char *text);
int lex_decode_int(const char *text, int64_t maximum, int64_t *out);
StatusCode lex_require_keys(const LineScan *scan,
                            const char *const *required, int nreq,
                            const char *const *optional, int nopt);

void dom_make_folder(Folder *folder, const char *fid, const char *parent,
                     int64_t size, int64_t files);
int dom_alerting(const Folder *folder);
StatusCode dom_check_linkage(const Registry *registry, const char *fid,
                             const char *parent);
int64_t dom_depth(const Registry *registry, const char *parent);

Folder *reg_lookup(Registry *registry, const char *fid);
const Folder *reg_lookup_const(const Registry *registry, const char *fid);
StatusCode reg_add(Registry *registry, const Folder *folder);
void reg_remove(Registry *registry, const char *fid);
void reg_update(Registry *registry, const char *fid, int64_t size, int64_t files);
int reg_count(const Registry *registry);
int reg_entries(const Registry *registry, const char *parent, Folder *out, int limit);
void reg_child_stats(const Registry *registry, const char *parent,
                     int *children, int64_t *bytes);
int64_t reg_total_bytes(const Registry *registry);
int64_t reg_total_files(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_record_add(Journal *journal, const Folder *folder);
void jrn_record_update(Journal *journal, const Folder *folder,
                       int64_t old_size, int64_t old_files);
void jrn_record_remove(Journal *journal, const Folder *folder);
int jrn_length(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int64_t steps, Registry *registry);

StatusCode ops_register(OperationEngine *engine, const LineScan *scan,
                        char *out, size_t cap);
StatusCode ops_update(OperationEngine *engine, const LineScan *scan,
                      char *out, size_t cap);
StatusCode ops_remove(OperationEngine *engine, const LineScan *scan,
                      char *out, size_t cap);
StatusCode ops_rollback(OperationEngine *engine, const LineScan *scan,
                        char *out, size_t cap);

int srch_compare(const void *left, const void *right);
int64_t srch_share_bp(int64_t size, int64_t total);
int srch_filter(const Registry *registry, const LineScan *scan,
                Folder *rows, int limit, StatusCode *status);
int srch_leaderboard(const Registry *registry, const LineScan *scan,
                     Ranked *ranked, int limit, int64_t *k, StatusCode *status);

Report met_report(const Registry *registry);
void met_print_filter(const Folder *rows, int n, const Registry *registry);
void met_print_leaderboard(const Ranked *ranked, int n, int64_t k);
void met_print_report(const Registry *registry);
void met_print_inspect(const Folder *folder, const Registry *registry);
#endif
