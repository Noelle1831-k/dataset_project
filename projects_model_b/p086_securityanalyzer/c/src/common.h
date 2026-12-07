#ifndef SECURITY_ANALYZER_COMMON_H
#define SECURITY_ANALYZER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ASSETS 512
#define MAX_FINDINGS 2048
#define MAX_FIELDS 8
#define ID_LEN 65
#define CVE_LEN 33
#define SEV_LEN 5
#define LINE_LEN 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_RANGE,
    ST_DUPLICATE,
    ST_STATE,
    ST_FULL
} StatusCode;

typedef struct {
    char key[24];
    char value[80];
} Field;

typedef struct {
    char command[16];
    Field fields[MAX_FIELDS];
    int field_count;
} Command;

int lex_parse(const char *line, Command *cmd);
const char *lex_field(const Command *cmd, const char *key);
bool lex_decode_int(const char *raw, int64_t *out);
bool lex_in_range(int64_t value, int64_t low, int64_t high);
bool lex_decode_word(const char *raw, size_t limit, char *out, size_t out_size);
bool lex_decode_upper(const char *raw, const char *const *choices, int count, char *out, size_t out_size);
bool lex_has_extra(const Command *cmd, const char *const *allowed, int count);

typedef struct {
    char asset_id[ID_LEN];
    char cve[CVE_LEN];
    char sev[SEV_LEN];
    int64_t cvss;
    bool open;
} Finding;

typedef struct {
    char id[ID_LEN];
    char host[ID_LEN];
    int64_t crit;
    Finding *findings;
    int count;
    int cap;
} Asset;

typedef struct {
    Asset *assets;
    int count;
    int cap;
} Registry;

typedef struct {
    int kind;
    char asset_id[ID_LEN];
    char cve[CVE_LEN];
} Entry;

typedef struct {
    Entry *entries;
    int count;
    int cap;
} Journal;

typedef struct {
    char **items;
    int count;
    int cap;
} Output;

void out_init(Output *out);
void out_add(Output *out, const char *text);
void out_free(Output *out);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
Asset *reg_find(Registry *reg, const char *id);
bool reg_add(Registry *reg, const Asset *asset);
bool reg_remove(Registry *reg, const char *id);
int reg_count_assets(const Registry *reg);
int reg_count_findings(const Registry *reg);
int reg_count_open(const Registry *reg);
int reg_count_closed(const Registry *reg);
int64_t reg_total_risk(const Registry *reg);

void jrn_init(Journal *jrn);
void jrn_free(Journal *jrn);
void jrn_record_register(Journal *jrn, const char *id);
void jrn_record_finding(Journal *jrn, const char *id, const char *cve);
void jrn_record_patch(Journal *jrn, const char *id, const char *cve);
int jrn_size(const Journal *jrn);
bool jrn_undo_last(Journal *jrn, Registry *reg);
int jrn_rollback(Journal *jrn, Registry *reg, int count);

void dom_asset_init(Asset *asset, const char *id, const char *host, int64_t crit);
void dom_asset_free(Asset *asset);
Finding *dom_asset_find(Asset *asset, const char *cve);
bool dom_asset_insert(Asset *asset, const char *cve, const char *sev, int64_t cvss);
bool dom_asset_erase(Asset *asset, const char *cve);
int64_t dom_weight(const char *sev);
int64_t dom_finding_risk(const Finding *finding);
int64_t dom_asset_risk(const Asset *asset);
int64_t dom_asset_posture(const Asset *asset);
int dom_asset_open(const Asset *asset);
int dom_asset_closed(const Asset *asset);
const char *dom_top_severity(const Asset *asset);

StatusCode ops_register(Registry *reg, Journal *jrn, const Command *cmd, Output *out);
StatusCode ops_finding(Registry *reg, Journal *jrn, const Command *cmd, Output *out);
StatusCode ops_patch(Registry *reg, Journal *jrn, const Command *cmd, Output *out);

typedef struct {
    char sev[SEV_LEN];
    char asset_id[ID_LEN];
    int status;
    bool has_cvss;
    int64_t cvss_min;
} Query;

typedef struct {
    const Asset *asset;
    int64_t risk;
    int64_t open;
} RankRef;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t spread;
    int64_t outliers;
} Stats;

int srch_collect(const Registry *reg, Finding **rows);
int srch_filter(const Registry *reg, const Query *query, Finding **rows);
void srch_leaderboard(const Registry *reg, int64_t limit, RankRef **ranks, int *count);
void srch_totals(const Finding *rows, int count, int64_t *open_count, int64_t *risk_sum);

void met_summarise(const int64_t *values, int count, Stats *stats);
void met_format_asset(const Asset *asset, char *buf, size_t size);
void met_format_finding(const Finding *finding, char *buf, size_t size);
void met_format_stats(const Stats *stats, char *buf, size_t size);

#endif
