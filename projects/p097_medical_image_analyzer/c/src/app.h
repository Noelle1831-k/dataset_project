#ifndef APP_H
#define APP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#define ID_MAX 32
#define TOKEN_MAX 64
#define MAX_TOKENS 8
#define MAX_STUDIES 256
#define MAX_LESIONS 2048
#define MAX_UNDO 4096
#define STORE_LESIONS_PER_STUDY 128
#define MAX_BATCH 64

#define AREA_MIN 1
#define AREA_MAX 100000
#define BP_MIN 0
#define BP_MAX 10000
#define COUNT_MIN 1
#define COUNT_MAX 50
#define AGE_MIN 0
#define AGE_MAX 120

#define FRAME_UNCREATE 1
#define FRAME_UNDELETE 2
#define FRAME_RESTORE 3

typedef struct {
    char lid[ID_MAX];
    char sid[ID_MAX];
    int area;
    int contrast;
    int margin;
    int count;
    int sev_bp;
    int malignant;
} Lesion;

typedef struct {
    char sid[ID_MAX];
    char modality[8];
    int age;
    char region[ID_MAX];
    char lesions[STORE_LESIONS_PER_STUDY][ID_MAX];
    int lesion_count;
} Study;

typedef struct {
    int kind;
    char lid[ID_MAX];
    Lesion snap;
} Frame;

typedef struct {
    Study studies[MAX_STUDIES];
    int study_count;
    Lesion lesions[MAX_LESIONS];
    int lesion_count;
    Frame undo[MAX_UNDO];
    int undo_count;
} Store;

int tokenize(const char *line, char toks[][TOKEN_MAX], int max_tokens);
int parse_int(const char *tok, int *out);
int clamp_value(int value, int low, int high);
int valid_modality(const char *tok);
int valid_field(const char *tok);
const char *tier_of(int sev_bp);
int severity_bp(int area, int contrast, int margin, int count);
int is_malignant(int area, int contrast, int margin);
void copy_id(char *dst, const char *src);

void store_reset(Store *store);
Study *find_study(Store *store, const char *sid);
Lesion *find_lesion(Store *store, const char *lid);
int add_study(Store *store, const char *sid, const char *modality, int age, const char *region);
int add_lesion(Store *store, const char *lid, const char *sid);
int remove_lesion(Store *store, const char *lid);
int lesions_of(Store *store, const char *sid, Lesion **out, int cap);
int all_lesions(Store *store, Lesion **out, int cap);
void lesion_recompute(Lesion *lesion);
void lesion_snapshot(const Lesion *lesion, Lesion *out);

int cmd_study(Store *store, char toks[][TOKEN_MAX], int nargs);
int cmd_lesion(Store *store, char toks[][TOKEN_MAX], int nargs);
int cmd_measure(Store *store, char toks[][TOKEN_MAX], int nargs);
int cmd_update(Store *store, char toks[][TOKEN_MAX], int nargs);
int cmd_delete(Store *store, char toks[][TOKEN_MAX], int nargs);

int undo_depth(Store *store);
int undo_last(Store *store);
int cmd_undo(Store *store, char toks[][TOKEN_MAX], int nargs);
int rollback_to(Store *store, int mark_value);

int cmd_query(Store *store, char toks[][TOKEN_MAX], int nargs);
int match_field(const Lesion *lesion, const char *field, int value);
int scan(Store *store, const char *field, int value);
int region_count(Store *store, const char *region);
int parse_rank_args(char toks[][TOKEN_MAX], int nargs, int *out);

int rank_compare(const Lesion *a, const Lesion *b);
void rank_sort(Lesion **items, int n);
int cmd_rank(Store *store, char toks[][TOKEN_MAX], int nargs);
const char *worst_tier(Lesion **items, int n);
int average_area(Lesion **items, int n);

int mean_bp(Lesion **items, int n);
int median_bp(Lesion **items, int n);
int count_critical(Lesion **items, int n);
int count_malignant(Lesion **items, int n);
void extremes(Lesion **items, int n, int *high, int *low);
void top_region(Store *store, char *out_region, int *out_count);
int cmd_stats(Store *store, char toks[][TOKEN_MAX], int nargs);
int cmd_report(Store *store, char toks[][TOKEN_MAX], int nargs);

int dispatch(Store *store, char toks[][TOKEN_MAX], int ntoks);
void run_batch(Store *store, int k);
int run_loop(void);

#endif
