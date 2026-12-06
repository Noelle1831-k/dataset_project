#ifndef ASTRO_APP_H
#define ASTRO_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 999999
#define MAX_OBJECTS 512
#define MAX_HISTORY 64
#define SCALE 1000000
#define RA_MAX 359999
#define DEC_MIN (-90000)
#define DEC_MAX 90000
#define MAG_MIN (-30000)
#define MAG_MAX 30000
#define LAT_MIN (-90000)
#define LAT_MAX 90000
#define LON_MIN (-180000)
#define LON_MAX 180000
#define UTC_MAX 1439
#define TOKEN_MAX 48
#define MAX_TOKENS 16
#define LINE_MAX 256

typedef struct {
    int id;
    char name[40];
    char kind[12];
    int ra;
    int dec;
    int mag;
    char cons[40];
} Object;

typedef struct {
    Object items[MAX_OBJECTS];
    int count;
} Catalog;

typedef struct {
    int id;
    int existed;
    Object before;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int lat;
    int lon;
    int utc;
    int active;
} Observer;

typedef struct {
    Catalog catalog;
    Observer observer;
    History history;
} AppState;

/* parser.c */
int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int parse_int(const char *tok, int *out);
int in_range(int value, int low, int high);
int is_lower_word(const char *tok, int max_len);
void lower_copy(const char *src, char *dst, size_t cap);
int parse_kind(const char *tok, char *out);
int starts_with(const char *text, const char *prefix);

/* store.c */
void catalog_init(Catalog *cat);
int catalog_count(const Catalog *cat);
int catalog_full(const Catalog *cat);
int catalog_find(Catalog *cat, int id);
int catalog_insert(Catalog *cat, const Object *obj);
int catalog_remove(Catalog *cat, int id);
int catalog_ids(const Catalog *cat, int *out, int cap);
void observer_init(Observer *obs);
void observer_configure(Observer *obs, int lat, int lon, int utc);
int observer_lst(const Observer *obs);
int normalize_deg(int value, int span);
int idiv(int num, int den);

/* history.c */
void history_init(History *hist);
void history_record(History *hist, int id, int existed, const Object *before);
int history_undo(History *hist, Catalog *cat);
void history_clear(History *hist);

/* mutations.c */
const char *add_object(Catalog *cat, History *hist, const Object *obj);
const char *delete_object(Catalog *cat, History *hist, int id);
const char *update_object(Catalog *cat, History *hist, int id,
                          const char *field, const char *text,
                          int has_int, int ival);
const char *configure_observer(Observer *obs, int lat, int lon, int utc);

/* query.c */
int sin_scaled(int angle_mdeg);
int cos_scaled(int angle_mdeg);
int hour_angle(int lst_mdeg, int ra_mdeg);
int altitude_mdeg(const Observer *obs, const Object *obj);
int object_matches(const Object *obj, const char *needle);
int search_catalog(Catalog *cat, const char *token, int *out, int cap);
int visible_catalog(Catalog *cat, const Observer *obs, int min_alt,
                    int max_mag, int *out, int cap);

/* ranking.c */
int rank_catalog(Catalog *cat, int k, int *out, int cap);
int magnitude_spread(Catalog *cat);

/* analytics.c */
void stats_line(Catalog *cat, char *buf, size_t cap);
int median_magnitude(Catalog *cat, int *mean_out);

/* main.c */
int dispatch_line(const char *line, AppState *state, char *out, size_t cap);

#endif
