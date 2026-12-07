#ifndef EVENTPLANNER_COMMON_H
#define EVENTPLANNER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_EVENTS 256
#define MAX_VENDORS 512
#define MAX_BOOKINGS 2048
#define MAX_FRAMES 64
#define MAX_TOKENS 20
#define TOKEN_LEN 40
#define ID_LEN 16
#define VENUE_LEN 24

enum { CAT_CATERER = 0, CAT_DECORATOR, CAT_ENTERTAINMENT, CAT_PHOTOGRAPHER, CAT_COUNT };
enum { TYPE_CONFERENCE = 0, TYPE_PARTY, TYPE_WEDDING, TYPE_COUNT };
enum { SORT_FEE = 0, SORT_RATING, SORT_ID, SORT_COUNT };

extern const char *CAT_NAMES[CAT_COUNT];
extern const char *TYPE_NAMES[TYPE_COUNT];
extern const char *SORT_NAMES[SORT_COUNT];

typedef struct { char id[ID_LEN]; int etype; int guests; int64_t budget; int date; char venue[VENUE_LEN]; int pref_mask; } Event;
typedef struct { char id[ID_LEN]; int cat; int64_t fee; int capacity; int rating; } Vendor;
typedef struct { char eid[ID_LEN]; char vid[ID_LEN]; int cat; int64_t fee; } Booking;
typedef struct { int events, vendors, bookings, rollbacks; } Counts;
typedef struct { Event events[MAX_EVENTS]; int nevents; Vendor vendors[MAX_VENDORS]; int nvendors; Booking bookings[MAX_BOOKINGS]; int nbookings; Counts counters; } Registry;
typedef struct { int nevents, nvendors, nbookings; Counts counters; } Frame;
typedef struct { Frame frames[MAX_FRAMES]; int depth; int total_records; } Journal;
typedef struct { char key[20]; char val[32]; } KV;

int lex_split(char *line, char toks[MAX_TOKENS][TOKEN_LEN]);
const char *lex_parse_kv(char toks[MAX_TOKENS][TOKEN_LEN], int start, int end, KV kv[], int *nkv);
const char *lex_check(const KV kv[], int nkv, const char *const req[], int nreq, const char *const opt[], int nopt);
const char *lex_get(const KV kv[], int nkv, const char *key);
const char *lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_id(const char *text, char out[ID_LEN]);
const char *lex_enum(const char *text, const char *const names[], int count, int *out);
const char *lex_cats(const char *text, int *mask);

const char *dom_date(const char *text, int *out);
const char *dom_event(const KV kv[], int nkv, Event *out);
const char *dom_vendor(const KV kv[], int nkv, Vendor *out);
int dom_score(const Event *event, const Vendor *vendor);

void reg_init(Registry *reg);
int reg_add_event(Registry *reg, const Event *event);
int reg_add_vendor(Registry *reg, const Vendor *vendor);
void reg_add_booking(Registry *reg, const Booking *booking);
Event *reg_event(Registry *reg, const char *id);
Vendor *reg_vendor(Registry *reg, const char *id);
int reg_is_booked(const Registry *reg, const char *eid, const char *vid);
int reg_category_booked(const Registry *reg, const char *eid, int cat);
int64_t reg_spent(const Registry *reg, const char *eid);
void reg_snapshot(const Registry *reg, Frame *frame);
void reg_restore(Registry *reg, const Frame *frame);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Frame *frame);
const char *jrn_rollback(Journal *journal, Registry *reg, int count);

Vendor *srch_pick_best(Registry *reg, const Event *event, int cat);
int srch_filter(Registry *reg, int cat, bool has_fee, int64_t maxfee, bool has_rating, int minrating,
                bool has_cap, int mincap, int mode, Vendor *rows[], int maxrows);
void met_render_vendor(const Vendor *vendor);
void met_render_rec(int cat, const Vendor *vendor, int score);
const char *met_report(Registry *reg, const Event *event);

const char *ops_register(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok);
const char *ops_vendor(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok);
const char *ops_recommend(Registry *reg, char toks[MAX_TOKENS][TOKEN_LEN], int ntok);
const char *ops_book(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok);
const char *ops_filter(Registry *reg, char toks[MAX_TOKENS][TOKEN_LEN], int ntok);
const char *ops_report(Registry *reg, char toks[MAX_TOKENS][TOKEN_LEN], int ntok);
const char *ops_rollback(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok);
#endif
