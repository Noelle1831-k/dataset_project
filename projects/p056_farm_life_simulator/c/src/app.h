#ifndef FARM_APP_H
#define FARM_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CROPS 200
#define MAX_ANIMALS 100
#define MAX_HISTORY 20
#define MAX_TOKENS 8
#define TOKEN_LEN 64
#define MAX_SEASONS 4
#define MAX_WEATHERS 4
#define MAX_CROPS_KINDS 3
#define MAX_ANIMAL_KINDS 3
#define MAX_GOODS 6

extern const char *const SEASON_NAMES[];
extern const char *const WEATHER_NAMES[];
extern const char *const CROP_NAMES[];
extern const char *const ANIMAL_NAMES[];
extern const char *const GOOD_NAMES[];
extern const int NUM_SEASONS;
extern const int NUM_WEATHERS;
extern const int NUM_CROP_KINDS;
extern const int NUM_ANIMAL_KINDS;
extern const int NUM_GOODS;
extern const long long CROP_COST[];
extern const long long CROP_GROW[];
extern const long long CROP_YIELD[];
extern const long long ANIMAL_COST[];
extern const long long ANIMAL_MATURE[];
extern const long long ANIMAL_INTERVAL[];
extern const long long ANIMAL_RATE[];
extern const long long ANIMAL_PRODUCT[];

typedef struct {
    int id;
    int kind;
    long long qty;
    long long age;
} Crop;

typedef struct {
    int id;
    int kind;
    long long qty;
    long long age;
} Animal;

typedef struct {
    long long cash;
    long long energy;
    long long day;
    int season;
    long long xp;
    Crop crops[MAX_CROPS];
    int crop_count;
    Animal animals[MAX_ANIMALS];
    int animal_count;
    long long stock[MAX_GOODS];
    int next_crop_id;
    int next_animal_id;
    long long total_harvested;
    long long total_sold;
    long long total_earned;
} Farm;

typedef struct {
    Farm items[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int id;
    int kind;
    long long qty;
    long long age;
    long long grow;
    long long value;
    char status[8];
} CropView;

typedef struct {
    char name[16];
    long long qty;
    long long price;
    long long value;
} GoodView;

int tokenize_line(const char *line, char tokens[][TOKEN_LEN]);
bool parse_integer(const char *text, long long *out);
void upper_text(const char *src, char *dst, size_t size);
int index_in(const char *const *names, int count, const char *token);

void init_farm(Farm *farm, long long cash, long long energy, int season);
bool crop_capacity(const Farm *farm);
bool animal_capacity(const Farm *farm);
long long farm_level(const Farm *farm);

long long market_price(const Farm *farm, int good);
long long demand_basis(const Farm *farm, int good);
long long crop_value(const Farm *farm, const Crop *crop);
long long stock_value(const Farm *farm);
long long animal_value(const Farm *farm);
long long net_worth(const Farm *farm);
const char *growth_label(const Crop *crop);
int stats_text(const Farm *farm, char lines[][160], int max_lines);
void sort_crop_views(CropView *items, int count);
void sort_good_views(GoodView *items, int count);
const Crop *best_crop(const Farm *farm, long long *value);
int top_good(const Farm *farm, long long *qty, long long *value);
int rank_lines(const Farm *farm, char lines[][160], int max_lines);

bool plant(Farm *farm, int kind, long long qty, char *message, size_t size);
bool step(Farm *farm, long long days, char *message, size_t size);
bool harvest(Farm *farm, long long crop_id, char *message, size_t size);
bool buy(Farm *farm, int kind, long long qty, char *message, size_t size);
bool sell(Farm *farm, int good, long long qty, char *message, size_t size);

void history_push(History *history, const Farm *farm);
bool history_undo(History *history, Farm *farm);
void history_clear(History *history);
int history_depth(const History *history);

void query_crops(const Farm *farm, const char *mode);
void query_animals(const Farm *farm, const char *mode);
void query_inventory(const Farm *farm);
void query_market(const Farm *farm);

#endif
