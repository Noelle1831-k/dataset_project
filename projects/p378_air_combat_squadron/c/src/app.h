#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLANES 512
#define MAX_TOKENS 12
#define TOKEN_LEN 64
#define HISTORY_LIMIT 32
#define MAX_CREDITS 1000000
#define MAX_FUEL 1000000
#define MAX_STAT 200

typedef struct {
    char pid[24];
    char cls[16];
    int atk;
    int defense;
    int speed;
    int cost;
    int missions;
    int kills;
    int damage;
} Plane;

typedef struct {
    char name[24];
    int credits;
    int fuel;
    int turn;
    int active;
    int count;
    Plane planes[MAX_PLANES];
} Squadron;

typedef struct {
    int head;
    int count;
    Squadron snaps[HISTORY_LIMIT];
} History;

int tokenize_line(char *line, char tokens[MAX_TOKENS][TOKEN_LEN]);
int parse_int(const char *text, int low, int high, int *out);
int parse_word(const char *text, int limit);
int valid_class(const char *text);
int valid_stat_field(const char *text);
int valid_query_field(const char *text);
int valid_op(const char *text);
int compare_values(int left, const char *op, int right);

void plane_init(Plane *p, const char *pid, const char *cls, int atk, int defense, int speed, int cost);
int plane_power(const Plane *p);
int plane_field(const Plane *p, const char *field);
void plane_set(Plane *p, const char *field, int value);
void squadron_reset(Squadron *sq, const char *name, int credits, int fuel);
Plane *squadron_find(Squadron *sq, const char *pid);
int squadron_insert(Squadron *sq, const Plane *plane);
int squadron_count(const Squadron *sq);
int squadron_total_power(const Squadron *sq);
int squadron_collect(const Squadron *sq, Plane **out);

int cmd_add(Squadron *sq, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN], int n);
int cmd_upgrade(Squadron *sq, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN], int n);
int cmd_mission(Squadron *sq, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN], int n);

History *history_create(void);
void history_destroy(History *hist);
void history_clear(History *hist);
void history_push(History *hist, const Squadron *sq);
int history_depth(const History *hist);
int history_undo(History *hist, Squadron *sq);
int cmd_undo(Squadron *sq, History *hist);

int cmd_query(Squadron *sq, char tokens[MAX_TOKENS][TOKEN_LEN], int n);
int cmd_rank(Squadron *sq, char tokens[MAX_TOKENS][TOKEN_LEN], int n);

int mean_of(int total, int count);
int median_of(const int *values, int count);
int count_outliers(const int *values, int count, int mean);
int cmd_stats(Squadron *sq);

int cmd_init(Squadron *sq, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN], int n);
int cmd_state(Squadron *sq, char tokens[MAX_TOKENS][TOKEN_LEN], int n);
int dispatch(Squadron *sq, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN], int n);

#endif
