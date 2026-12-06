#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 512
#define MAX_HISTORY 1024
#define MAX_TOKENS 8
#define LINE_MAX 512
#define SYMPTOM_MAX 33
#define BASIS 10000
#define RISK_SCALE 1000
#define RISK_DEN 1440

typedef struct {
    int id;
    int day;
    char symptom[SYMPTOM_MAX];
    int severity;
    int duration;
} Entry;

typedef struct {
    int id;
    int existed;
    Entry prior;
} HistRec;

typedef struct {
    Entry records[MAX_ENTRIES];
    int count;
    HistRec history[MAX_HISTORY];
    int hcount;
} App;

/* parser.c */
int split_line(char *line, char *tok[], int max);
int parse_int(const char *text, int *out);
int parse_range(const char *text, int lo, int hi, int *out);
int is_symptom(const char *text);
int is_selector(const char *text);
int starts_with(const char *text, const char *prefix);

/* store.c */
void store_init(App *app);
int store_find(App *app, int id);
Entry *store_by_id(App *app, int id);
int store_append(App *app, const Entry *item);
void store_remove_at(App *app, int index);

/* mutations.c */
void handle_add(App *app, char *tok[], int n);
void handle_update(App *app, char *tok[], int n);
void handle_del(App *app, char *tok[], int n);

/* history.c */
void hist_record(App *app, int id, const Entry *prior);
int hist_restore(App *app, const HistRec *rec);
void handle_undo(App *app);

/* query.c */
int query_less(const Entry *left, const Entry *right);
int query_matches(App *app, const char *selector, int *out);
void handle_list(App *app, char *tok[]);
int count_symptoms(App *app);

/* ranking.c */
int risk_score(const Entry *item);
int rank_less(const Entry *left, const Entry *right);
void handle_rank(App *app, char *tok[]);

/* analytics.c */
int mean_severity(const int *values, int n);
int median_severity(int *values, int n);
void peak_symptom(App *app, char *out, int width);
void handle_stats(App *app);
void handle_trend(App *app, char *tok[]);

#endif
