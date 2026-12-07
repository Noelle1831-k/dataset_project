#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 1000000000LL
#define MAX_BYTES 1000000000LL
#define MAX_PORT 65535LL
#define MAX_FLAGS 15LL
#define MAX_COUNT 1000000LL
#define HISTORY_LIMIT 128
#define MAX_TOKENS 16
#define NAME_MAX_LEN 16
#define NAME_CAP 20

#define FLAG_INBOUND 1
#define FLAG_AUTHFAIL 2
#define FLAG_EXTERNAL 4
#define FLAG_BULK 8

typedef struct {
    int id;
    char src[NAME_CAP];
    char dst[NAME_CAP];
    int port;
    long long bytes;
    int flags;
} Flow;

typedef struct {
    char error[24];
    int id;
    int score;
} MutationResult;

typedef struct {
    char error[24];
    char op[8];
    int id;
    int score;
} UndoResult;

typedef struct {
    char op[8];
    int id;
    long long bytes;
    int flags;
    Flow snapshot;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    int len;
    int cap;
} Journal;

typedef struct {
    Flow *items;
    int len;
    int cap;
    long long order;
} Store;

typedef struct {
    char *items[MAX_TOKENS];
    int count;
} Tokens;

typedef struct {
    char *data;
    size_t len;
    size_t cap;
} Buffer;

int tokenize(char *line, Tokens *tokens);
bool is_name(const char *text);
bool parse_strict_int(const char *text, long long *value);
bool parse_bounded(const Tokens *tokens, int index, long long low, long long high, long long *value);
void classify_error(const Tokens *tokens, int index, long long low, long long high, char *out, size_t out_size);

void buf_init(Buffer *buf);
void buf_free(Buffer *buf);
void buf_line(Buffer *buf, const char *format, ...);

void make_flow(Flow *out, int id, const char *src, const char *dst, int port, long long bytes, int flags);
int volume_component(long long bytes);
int risk_score(const Flow *flow);
void risk_band(int score, char *out, size_t out_size);

void store_init(Store *store);
void store_free(Store *store);
int store_count(const Store *store);
int store_find(const Store *store, int id);
Flow *store_get(Store *store, int id);
bool store_insert(Store *store, const Flow *flow);
bool store_remove(Store *store, int id);

void add_flow(Store *store, Journal *journal, const Tokens *tokens, MutationResult *out);
void update_flow(Store *store, Journal *journal, const Tokens *tokens, MutationResult *out);
void delete_flow(Store *store, Journal *journal, const Tokens *tokens, MutationResult *out);

void journal_init(Journal *journal);
void journal_free(Journal *journal);
void journal_add(Journal *journal, const Flow *flow);
void journal_update(Journal *journal, int id, long long bytes, int flags);
void journal_delete(Journal *journal, const Flow *flow);
void journal_undo(Journal *journal, Store *store, UndoResult *out);

void show_flow(Store *store, const Tokens *tokens, Buffer *out);
void filter_flows(Store *store, const Tokens *tokens, Buffer *out);

void top_flows(Store *store, const Tokens *tokens, Buffer *out);

long long lower_median(long long *values, int count);
void stat_report(Store *store, Buffer *out);

void dispatch(Store *store, Journal *journal, const Tokens *tokens, Buffer *out);
int run_stream(void);

#endif
