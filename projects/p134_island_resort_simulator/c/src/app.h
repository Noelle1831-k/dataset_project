#ifndef APP_H
#define APP_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FACILITIES 64
#define MAX_GUESTS 128
#define MAX_HISTORY 50
#define MAX_TOKENS 16
#define KIND_HOTEL 1
#define KIND_RESTAURANT 2
#define KIND_WATER 3
#define KIND_SPA 4
#define PREF_ANY 5
#define CMD_INIT 1
#define CMD_BUILD 2
#define CMD_GUEST 3
#define CMD_STEP 4
#define CMD_UNDO 5
#define CMD_REPORT 6
#define CMD_RANK 7
#define CMD_QUIT 8

typedef struct {
    int kind;
    int size;
    int appeal;
    int capacity;
    int upkeep;
    long long fid;
    long long income;
} Facility;

typedef struct {
    long long gid;
    int party;
    int pref;
    int nights;
    int stayed;
    bool active;
    long long spent;
    long long happy_sum;
} Guest;

typedef struct {
    bool initialized;
    long long capital;
    int day;
    int nfac;
    int nguest;
    Facility facilities[MAX_FACILITIES];
    Guest guests[MAX_GUESTS];
    long long revenue_total;
    long long upkeep_total;
    long long happy_total;
    long long stayed_total;
} State;

typedef struct {
    State state;
} Snapshot;

typedef struct {
    long long cost;
    long long upkeep;
    long long capacity;
    long long appeal;
} Metrics;

typedef struct {
    long long score;
    long long income;
    long long fid;
    int kind;
} RankRow;

int tokenize(char *line, char *tokens[], int max_tokens);
bool parse_int(const char *tok, long long lo, long long hi, long long *value);
int parse_type(const char *tok);
int parse_pref(const char *tok);
const char *type_name(int kind);
int command_of(const char *tok);
bool arity(int count, int expected);
void state_reset(State *state, long long capital);
int find_facility(const State *state, long long fid);
int find_guest(const State *state, long long gid);
long long total_capacity(const State *state);
long long total_appeal(const State *state);
long long total_upkeep(const State *state);
int active_count(const State *state);
long long occupied_party(const State *state);
bool type_exists(const State *state, int kind);
void store_facility(State *state, const Facility *item);
void store_guest(State *state, const Guest *item);
Metrics metrics_for(int kind, int size);
long long satisfaction(const State *state, const Guest *guest, long long cap, long long appeal, long long occupied);
void distribute(State *state, const Guest *guest, long long amount);
long long average(long long total, long long count);
long long fac_score(const Facility *facility);
void cmd_build(State *state, char *tokens[], int count);
void cmd_guest(State *state, char *tokens[], int count);
void cmd_step(State *state, char *tokens[], int count);
void history_reset(void);
void history_push(const State *state);
bool history_undo(State *state, int count);
void cmd_undo(State *state, char *tokens[], int count);
void report_facility(const State *state, long long fid);
void report_guest(const State *state, long long gid);
void report_stats(const State *state);
void cmd_report(State *state, char *tokens[], int count);
void cmd_rank(const State *state, char *tokens[], int count);
#endif
