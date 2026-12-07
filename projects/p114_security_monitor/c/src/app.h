#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IDENT 32
#define MAX_EVENTS 2048
#define MAX_RULES 512
#define MAX_ALERTS 8192
#define MAX_HISTORY 4096
#define TOKEN_COUNT 10
#define TOKEN_LEN 64
#define ID_LEN 40

#define HISTORY_EVENT 0
#define HISTORY_RULE 1
#define HISTORY_SCAN 2
#define HISTORY_ACK 3

typedef struct Tokens {
    int count;
    char text[TOKEN_COUNT][TOKEN_LEN];
} Tokens;

typedef struct Event {
    char id[ID_LEN];
    char src[ID_LEN];
    char dst[ID_LEN];
    long long port;
    long long bytes;
    int deny;
} Event;

typedef struct Rule {
    char id[ID_LEN];
    char pattern[ID_LEN];
    int severity;
    long long threshold;
} Rule;

typedef struct Alert {
    char id[ID_LEN];
    char event_id[ID_LEN];
    char rule_id[ID_LEN];
    int severity;
    long long bytes;
    int acked;
} Alert;

typedef struct HistoryEntry {
    int kind;
    int index;
    int created;
    Event old_event;
} HistoryEntry;

typedef struct Engine {
    Event events[MAX_EVENTS];
    int event_count;
    Rule rules[MAX_RULES];
    int rule_count;
    Alert alerts[MAX_ALERTS];
    int alert_count;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
    long long next_alert;
} Engine;

typedef struct RankRow {
    char src[ID_LEN];
    long long bytes;
    long long denied;
    long long alerts;
    long long pending;
    long long severity;
    long long score;
} RankRow;

typedef struct Stats {
    long long events;
    long long rules;
    long long alerts;
    long long pending;
    long long bytes;
    long long avg;
    long long median;
    long long deny;
} Stats;

int tokenize_line(char *line, Tokens *tokens);
int parse_long_long(const char *token, long long low, long long high,
                    long long *value);
int valid_ident(const char *token);
int parse_action(const char *token, int *deny);

void engine_init(Engine *engine);
int find_event(const Engine *engine, const char *event_id);
int find_rule(const Engine *engine, const char *rule_id);
int find_alert(const Engine *engine, const char *alert_id);
void remove_event(Engine *engine, int index);
void remove_rule(Engine *engine, int index);
int event_capacity(const Engine *engine);
int rule_capacity(const Engine *engine);
int alert_capacity(const Engine *engine);
int history_capacity(const Engine *engine);

int record_event_add(Engine *engine, int index);
int record_event_update(Engine *engine, int index, const Event *old_event);
int record_rule_add(Engine *engine, int index);
int record_scan(Engine *engine, int first_alert);
int record_ack(Engine *engine, int index);
const char *undo_last(Engine *engine);

int rule_matches(const Rule *rule, const Event *event);
void cmd_event(Engine *engine, const Tokens *tokens);
void cmd_rule(Engine *engine, const Tokens *tokens);
void cmd_scan(Engine *engine, const Tokens *tokens);
void cmd_ack(Engine *engine, const Tokens *tokens);

void cmd_list(Engine *engine, const Tokens *tokens);
void list_events(Engine *engine, const Tokens *tokens);
void list_alerts(Engine *engine, const Tokens *tokens);

int aggregate_sources(const Engine *engine, RankRow *rows);
void rank_rows(RankRow *rows, int count);
void cmd_rank(Engine *engine, const Tokens *tokens);

Stats collect_stats(const Engine *engine);
void cmd_stats(Engine *engine, const Tokens *tokens);

int dispatch(Engine *engine, const Tokens *tokens);
int run_stream(FILE *input);

#endif
