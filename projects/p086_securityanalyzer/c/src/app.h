#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ASSETS 512
#define MAX_VULNS 1024
#define MAX_UNDO 4096
#define MAX_TOKENS 16
#define ID_MAX 33
#define TOKEN_MAX 128

typedef struct {
    char aid[ID_MAX];
    char name[ID_MAX];
    int tier;
} Asset;

typedef struct {
    char vid[ID_MAX];
    char aid[ID_MAX];
    int severity;
    int score_bp;
    int patched;
} Vuln;

typedef struct {
    Asset assets[MAX_ASSETS];
    int asset_count;
    Vuln vulns[MAX_VULNS];
    int vuln_count;
} Store;

typedef struct {
    char kind[8];
    char ident[ID_MAX];
} UndoEntry;

typedef struct {
    UndoEntry entries[MAX_UNDO];
    int count;
} UndoStack;

void store_init(Store *store);
Asset *store_asset(Store *store, const char *aid);
Vuln *store_vuln(Store *store, const char *vid);
int store_add_asset(Store *store, const Asset *asset);
int store_add_vuln(Store *store, const Vuln *vuln);
int store_drop_asset(Store *store, const char *aid);
int store_drop_vuln(Store *store, const char *vid);

int tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int parse_int(const char *tok, long long *out);
int parse_bounded(const char *tok, int lo, int hi, int *out);
int is_id(const char *tok);

void cmd_asset(Store *store, UndoStack *hist, char tokens[][TOKEN_MAX], int n);
void cmd_vuln(Store *store, UndoStack *hist, char tokens[][TOKEN_MAX], int n);
void cmd_patch(Store *store, UndoStack *hist, char tokens[][TOKEN_MAX], int n);

void undo_push(UndoStack *hist, const char *kind, const char *ident);
void undo_apply(Store *store, UndoStack *hist);

void list_findings(Store *store, int min_sev);
void rank_assets(Store *store, int k);
void audit_summary(Store *store);

long long asset_score(Store *store, const Asset *asset);
void asset_scores(Store *store, long long scores[]);
long long lower_median(const long long values[], int n);
int critical_count(Store *store);

void dispatch(Store *store, UndoStack *hist, char tokens[][TOKEN_MAX], int n);

#endif
