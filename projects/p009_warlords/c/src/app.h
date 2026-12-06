#ifndef WARLORDS_APP_H
#define WARLORDS_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROVINCES 256
#define MAX_HISTORY 512
#define MAX_TOKENS 16
#define TOKEN_LEN 64
#define MAX_LINES 300
#define LINE_LEN 256

typedef struct {
    int id;
    char name[33];
    char owner[33];
    char terrain[12];
    int troops;
    int gold;
} Province;

typedef struct {
    Province items[MAX_PROVINCES];
    int count;
} World;

typedef struct {
    int ok;
    char message[LINE_LEN];
} Result;

typedef struct {
    int ok;
    char lines[MAX_LINES][LINE_LEN];
    int count;
} Lines;

typedef struct {
    int count;
    int troops;
    int gold;
    int mean;
    int median;
    int maximum;
} Stats;

int parser_tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
int parser_is_ident(const char *text);
int parser_parse_bounded(const char *text, int low, int high, int *value);
int parser_is_terrain(const char *text);
int parser_parse_positive(const char *text, int *value);
int parser_parse_amount(const char *text, int *value);

void store_init(World *world);
void store_clear(World *world);
void store_copy(World *target, const World *source);
int store_find_index(const World *world, int province_id);
Province *store_get(World *world, int province_id);
int store_count(const World *world);
void store_add(World *world, int province_id, const char *name,
               const char *owner, const char *terrain, int troops, int gold);
int store_capacity(const char *terrain);
int store_defense(const char *terrain);
int store_attack(const char *terrain);
int store_score_bonus(const char *terrain);

void history_record(World *world);
void history_clear(void);
int history_depth(void);
Result history_undo(World *world, char tokens[][TOKEN_LEN], int count);

Result mutations_add(World *world, char tokens[][TOKEN_LEN], int count);
Result mutations_build(World *world, char tokens[][TOKEN_LEN], int count);
Result mutations_raid(World *world, char tokens[][TOKEN_LEN], int count);

int query_filter(World *world, const char *owner, int has_owner,
                 const char *terrain, int has_terrain, Province **rows);
void query_format(const Province *province, char *buffer);
Lines query_command(World *world, char tokens[][TOKEN_LEN], int count);
int query_count_by_owner(World *world, const char *owner);
Province *query_strongest_owned(World *world, const char *owner);

int ranking_score(const Province *province);
int ranking_collect(World *world, int limit, const char *owner,
                    int has_owner, Province **rows);
Lines ranking_command(World *world, char tokens[][TOKEN_LEN], int count);

Stats analytics_collect(World *world, const char *owner, int has_owner);
void analytics_stats_line(World *world, const char *owner, int has_owner,
                          char *buffer);
int analytics_power_total(World *world, const char *owner, int has_owner);

int dispatch(World *world, char tokens[][TOKEN_LEN], int count, Lines *output);
int run_stream(void);

#endif
