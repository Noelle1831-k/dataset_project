#ifndef APP_H
#define APP_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 64
#define MAX_HISTORY 1024
#define MAX_TOKENS 16
#define TOKEN_LEN 40

typedef struct {
    int count;
    char item[MAX_TOKENS][TOKEN_LEN];
} TokenList;

typedef struct {
    char cid[20];
    int speed;
    int eff;
    int pos;
    int fuel;
    int elapsed;
    int points;
    int finished;
} Car;

typedef struct {
    char label[16];
    Car cars[MAX_CARS];
    int count;
    int retired;
} Snapshot;

typedef struct {
    int initialized;
    int track_len;
    int time_limit;
    int fuel_cap;
    Car cars[MAX_CARS];
    int count;
    int retired;
    Snapshot history[MAX_HISTORY];
    int history_count;
} State;

int parse_line(const char *line, TokenList *tokens);
int parse_int(const char *text, int low, int high, int *value);
int parse_id(const char *text);

void store_init(State *state, int track_len, int time_limit, int fuel_cap);
int store_find_index(const State *state, const char *cid);
Car *store_find(State *state, const char *cid);
int store_add(State *state, const char *cid, int speed, int eff);
void store_remove(State *state, int index);

int history_record(State *state, const char *label);
int history_undo(State *state, char *label_out);

void mut_init(State *state, const TokenList *cmd);
void mut_add(State *state, const TokenList *cmd);
void mut_tune(State *state, const TokenList *cmd);
void mut_retire(State *state, const TokenList *cmd);
void mut_drive(State *state, const TokenList *cmd);

void query_status(State *state, const TokenList *cmd);
void ranking_print(State *state, const TokenList *cmd);
void analytics_print(State *state, const TokenList *cmd);
#endif
