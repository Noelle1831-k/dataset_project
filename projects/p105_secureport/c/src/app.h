#ifndef SECUREPORT_APP_H
#define SECUREPORT_APP_H

#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SP_MAX_PORTS 64
#define SP_MAX_SCORE 1000LL
#define SP_MAX_BYTES 1000000LL
#define SP_PORT_MIN 1LL
#define SP_PORT_MAX 65535LL
#define SP_MAX_TOP 64
#define SP_MAX_HISTORY 512
#define SP_MAX_TOKENS 64
#define SP_MAX_OUTPUT 72
#define SP_MAX_LINE 160
#define SP_OUTLIER_SLOPE 5LL
#define SP_OUTLIER_BASE 3LL

typedef struct Port {
    char id[20];
    char proto[8];
    char action[8];
    long long port;
    long long score;
    long long hits;
    long long accepted;
    long long denied;
    long long bytes;
} Port;

typedef struct Registry {
    Port ports[SP_MAX_PORTS];
    int count;
    int capacity;
} Registry;

typedef struct JournalEntry {
    char kind[8];
    char id[20];
    Port snapshot;
} JournalEntry;

typedef struct Journal {
    JournalEntry entries[SP_MAX_HISTORY];
    int count;
} Journal;

typedef struct Response {
    char lines[SP_MAX_OUTPUT][SP_MAX_LINE];
    int count;
} Response;

void response_init(Response *response);
void response_push(Response *response, const char *line);
void upper_copy(const char *text, char *out, size_t size);

int tokenize(char *line, char *tokens[], int max_tokens);
bool is_digit_char(char ch);
bool is_alnum_char(char ch);
bool parse_int(const char *text, long long *out);
bool valid_id(const char *text);
bool valid_proto(const char *text);
bool valid_action(const char *text);
bool valid_verdict(const char *text);
bool is_field(const char *text);
bool in_bounds(long long value, long long low, long long high);
bool port_in_range(long long value);
bool score_in_range(long long value);
bool bytes_in_range(long long value);

void new_store(Registry *store);
int count_ports(const Registry *store);
bool is_full(const Registry *store);
int find_by_id(const Registry *store, const char *pid);
int find_by_binding(const Registry *store, long long port, const char *proto);
Port new_port(const char *pid, long long port, const char *proto,
              const char *action, long long score);
int insert_port(Registry *store, const Port *item);
int remove_port(Registry *store, const char *pid, Port *removed);
int replace_port(Registry *store, const char *pid, const Port *snapshot);

void journal_init(Journal *journal);
void journal_push(Journal *journal, const char *kind, const char *pid,
                  const Port *snapshot);
int journal_depth(const Journal *journal);
void undo(Registry *store, Journal *journal, Response *response);

void add_port(Registry *store, Journal *journal, char *args[], int nargs,
              Response *response);
void update_port(Registry *store, Journal *journal, char *args[], int nargs,
                 Response *response);
void delete_port(Registry *store, Journal *journal, char *args[], int nargs,
                 Response *response);
void connect_port(Registry *store, Journal *journal, char *args[], int nargs,
                  Response *response);

int ordered_ports(const Registry *store, Port *out);
bool action_matches(const Port *item, const char *action);
void format_record(const Port *item, char *out, size_t size);
void list_ports(const Registry *store, char *args[], int nargs,
                Response *response);
void range_scan(const Registry *store, char *args[], int nargs,
                Response *response);

int ranked_ports(const Registry *store, Port *out);
void format_rank(int position, const Port *item, char *out, size_t size);
void top_ports(const Registry *store, char *args[], int nargs,
               Response *response);

void compute_totals(const Registry *store, long long totals[5]);
long long mean_score(const Registry *store);
long long median_score(const Registry *store);
int outlier_count(const Registry *store, long long mean);
void stats(const Registry *store, Response *response);

void dispatch(Registry *store, Journal *journal, char *tokens[], int ntokens,
              Response *response);
int run(void);

#endif
