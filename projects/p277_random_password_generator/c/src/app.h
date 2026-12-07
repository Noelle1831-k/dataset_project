#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>

#define MAX_PROFILES 64
#define MAX_HISTORY 64
#define MAX_NAME 24
#define MAX_PASSWORD 129
#define MAX_TOKEN 160
#define MAX_TOKENS 16
#define MAX_LINE 512
#define DEFAULT_SEED 20260401

typedef struct {
    char name[MAX_NAME];
    int length;
    int classes;
    int noambig;
} Profile;

typedef struct {
    Profile profiles[MAX_PROFILES];
    int count;
    int seed;
    uint32_t prng;
} Store;

typedef struct {
    char action[16];
    char name[MAX_NAME];
    int has_before;
    Profile before;
} Snapshot;

typedef struct {
    Snapshot items[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int length;
    int score;
    int classes;
    int unique;
    int ambiguous;
} PasswordInfo;

typedef struct {
    long long total;
    long long total_length;
    int length_counts[129];
    int min_score;
    int max_score;
} Stats;

/* parser.c */
int tokenize_line(char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_int(const char *text, long long *out);
int valid_name(const char *name);
int parse_classes(const char *text, int *mask);
void classes_text(int mask, char *out);
int parse_flag(const char *text, int *flag);
int valid_password(const char *text);

/* store.c */
void store_init(Store *store);
int store_find(Store *store, const char *name);
int store_remove(Store *store, const char *name);
void store_upsert(Store *store, const Profile *profile);
void store_reset_seed(Store *store, int seed);
uint32_t store_next_rand(Store *store);
int store_rand_below(Store *store, int bound);
int class_pool_text(int mask, int bit, int noambig, char *out);
int combined_pool_text(int mask, int noambig, char *out);
int pool_size(int mask, int noambig);

/* mutations.c */
const char *add_profile(Store *store, History *history, const char *name,
                        int length, int classes, int noambig);
const char *update_profile(Store *store, History *history, const char *name,
                           int length, int classes, int noambig);
const char *delete_profile(Store *store, History *history, const char *name);
const char *generate_passwords(Store *store, const char *name, int count,
                               Stats *stats, char passwords[][MAX_PASSWORD]);

/* history.c */
void history_init(History *history);
void history_record(History *history, const char *action, const char *name,
                    const Profile *before);
int history_undo(History *history, Store *store, Snapshot *result);

/* query.c */
int query_matches(const Profile *profile, const char *mode);
int query_filtered(Store *store, const char *mode, Profile out[MAX_PROFILES]);
void format_item(const Profile *profile, char *out);

/* ranking.c */
int floor_log2(int value);
int ranking_capacity(const Profile *profile);
int ranking_top(Store *store, int limit, Profile out[MAX_PROFILES]);

/* analytics.c */
void stats_init(Stats *stats);
void stats_record(Stats *stats, const PasswordInfo *info);
long long stats_median_length(Stats *stats);
PasswordInfo analyze_password(const char *password);

#endif
