#ifndef EVENTPLANNER_APP_H
#define EVENTPLANNER_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VENDORS 256
#define MAX_EVENTS 128
#define MAX_HISTORY 128
#define MAX_REQS 4
#define MAX_TOKS 10
#define LINE_CAP 1024

typedef struct {
    int vid;
    char category[16];
    char name[32];
    char tags[32];
    int price;
    int capacity;
    int rating;
} Vendor;

typedef struct {
    int eid;
    char etype[16];
    int guests;
    int budget;
    int date;
    int req_count;
    char reqs[MAX_REQS][16];
} Event;

typedef struct {
    Vendor vendors[MAX_VENDORS];
    int vendor_count;
    Event events[MAX_EVENTS];
    int event_count;
} Store;

typedef struct {
    Store snaps[MAX_HISTORY];
    int depth;
} History;

typedef struct {
    int assigned_count;
    const Vendor *assigned_vendor[MAX_REQS];
    char assigned_cat[MAX_REQS][16];
    int missed_count;
    char missed[MAX_REQS][16];
    long long remaining;
} Plan;

int tokenize(char *line, char *toks[], int max_toks);
bool parse_int(const char *tok, int low, int high, int *out);
bool parse_category(const char *tok, char *out);
bool parse_name(const char *tok, char *out);
bool parse_tags(const char *tok, char *out);
bool parse_event_type(const char *tok, char *out);
bool parse_requirements(const char *tok, Event *event);

void store_init(Store *store);
Vendor *find_vendor(Store *store, int vid);
Event *find_event(Store *store, int eid);
bool add_vendor(Store *store, const Vendor *vendor);
bool add_event(Store *store, const Event *event);

void cmd_event(Store *store, History *hist, char *toks[], int count);
void cmd_vendor(Store *store, History *hist, char *toks[], int count);
void cmd_update(Store *store, History *hist, char *toks[], int count);
void cmd_remove(Store *store, History *hist, char *toks[], int count);

void hist_init(History *hist);
void hist_push(History *hist, const Store *store);
bool hist_undo(History *hist, Store *store);
void cmd_undo(Store *store, History *hist);

void cmd_query(Store *store, char *toks[], int count);

long long vendor_score(const Vendor *vendor, const Event *event);
bool eligible(const Vendor *vendor, const Event *event);
bool better(const Vendor *candidate, const Vendor *current, const Event *event);
Plan plan_event(Store *store, const Event *event);
void cmd_plan(Store *store, char *toks[], int count);
void cmd_recommend(Store *store, char *toks[], int count);

long long median_price(const int *prices, int count);
void cmd_stats(Store *store, char *toks[], int count);

#endif
