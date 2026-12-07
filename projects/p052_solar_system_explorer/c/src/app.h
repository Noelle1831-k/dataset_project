#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOKEN_MAX 64
#define MAX_TOKENS 16
#define BODY_COUNT 11
#define MAX_SHIPS 40
#define HULL_CAP 100
#define HISTORY_CAP 200

typedef struct {
  const char *code;
  const char *kind;
  int dist;
  int sci;
  const char *parent;
  int hazard;
} Body;

typedef struct {
  char id[16];
  int fuel;
  int hull;
  int pos;
  int science;
  int scans;
  int lost;
  int visited[BODY_COUNT];
  int scanned[BODY_COUNT];
} Ship;

typedef struct {
  Ship ships[MAX_SHIPS];
  int count;
} Store;

typedef struct {
  Store snaps[HISTORY_CAP];
  int len;
} History;

extern const Body BODIES[BODY_COUNT];

int tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int parse_integer(const char *text, long long *out);
int parse_range(const char *text, int low, int high, int *out);
int valid_id(const char *text);

void new_store(Store *st);
int find_body(const char *code);
int travel_cost(int from_idx, int to_idx);
Ship *find_ship(Store *st, const char *id);
int add_ship(Store *st, const char *id, int fuel, int hull);
const char *status_text(const Ship *ship);

void push(History *log, const Store *current);
int depth(const History *log);
void restore(Store *current, const Store *snapshot);
int op_undo(Store *current, History *log, char (*args)[TOKEN_MAX], int argc,
    char *out, size_t cap);

int op_init(Store *st, History *log, char (*args)[TOKEN_MAX], int argc,
    char *out, size_t cap);
int op_visit(Store *st, History *log, char (*args)[TOKEN_MAX], int argc,
    char *out, size_t cap);
int op_scan(Store *st, History *log, char (*args)[TOKEN_MAX], int argc,
    char *out, size_t cap);
int op_repair(Store *st, History *log, char (*args)[TOKEN_MAX], int argc,
    char *out, size_t cap);

int ship_score(const Ship *ship);
int median_of(const int *values, int n);
int op_report(Store *st, char (*args)[TOKEN_MAX], int argc, char *out, size_t cap);
int op_stats(Store *st, char (*args)[TOKEN_MAX], int argc, char *out, size_t cap);

int body_order(int *order);
int matches(const char *mode, int body_idx, const Ship *ship);
int body_line(int body_idx, const Ship *ship, char *out, size_t cap);
int op_catalog(Store *st, char (*args)[TOKEN_MAX], int argc, char *out, size_t cap);

int ranked_ships(Store *st, Ship **ships);
int op_rank(Store *st, char (*args)[TOKEN_MAX], int argc, char *out, size_t cap);

#endif
