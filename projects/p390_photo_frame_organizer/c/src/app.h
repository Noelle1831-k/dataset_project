#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 16
#define TOKEN_LEN 64
#define FIELD_LEN 64
#define MAX_FRAME_TAGS 16
#define MAX_FRAMES 4096
#define MAX_CATS 512
#define MAX_PHOTOS 1024
#define MAX_ENTRIES 2000
#define HISTORY_LIMIT 64

typedef struct {
    char fid[FIELD_LEN];
    char name[FIELD_LEN];
    char category[FIELD_LEN];
    int width;
    int height;
    int rating;
    int active;
    char tags[MAX_FRAME_TAGS][FIELD_LEN];
    int tagCount;
} Frame;

typedef struct {
    char name[FIELD_LEN];
    char theme[FIELD_LEN];
    int frames;
    int active;
} Category;

typedef struct {
    char photo[FIELD_LEN];
    char fid[FIELD_LEN];
    int active;
} PhotoLink;

typedef struct {
    Frame frames[MAX_FRAMES];
    int order[MAX_FRAMES];
    int orderCount;
    Category cats[MAX_CATS];
    int catCount;
    PhotoLink photos[MAX_PHOTOS];
    int photoCount;
    long long tagsTotal;
    long long applied;
} Store;

typedef struct {
    int seq;
    char kind[FIELD_LEN];
    char a[FIELD_LEN];
    char b[FIELD_LEN];
    long long num;
    int hasSnap;
    Frame snap;
    int hasPrev;
    char prevPhoto[FIELD_LEN];
} Entry;

typedef struct {
    Entry items[MAX_ENTRIES + 1];
    int count;
    int seq;
} History;

/* parser */
void copy_field(char *dst, const char *src, int size);
int tokenize_line(const char *line, char tokens[MAX_TOKENS][TOKEN_LEN]);
int is_lower_ident(const char *text);
int is_command_word(const char *text);
int parse_digits(const char *text, long long *out);
int parse_ranged(const char *text, long long low, long long high, long long *out);
int token_count_is(int count, int wanted);
void print_err(const char *code);

/* store */
void store_init(Store *store);
int find_frame(Store *store, const char *fid);
int find_category(Store *store, const char *name);
int frame_has_tag(const Frame *frame, const char *tag);
int frame_add_tag(Frame *frame, const char *tag);
int frame_drop_tag(Frame *frame, const char *tag);
int put_frame(Store *store, const Frame *frame);
int remove_frame(Store *store, const char *fid, Frame *out);
int put_category(Store *store, const Category *category);
int remove_category(Store *store, const char *name, Category *out);
int photo_find(Store *store, const char *photo);
void photo_set(Store *store, const char *photo, const char *fid);
void photo_clear(Store *store, const char *photo);

/* history */
int history_record(History *history, const char *kind, const char *a, const char *b, long long num);
void history_attach_frame(History *history, int index, const Frame *frame);
void history_attach_prev(History *history, int index, int hasPrev, const char *prev);
int history_pop(History *history, Entry *out);
void history_render(History *history, int limit);

/* mutations */
void cmd_add_frame(Store *store, History *history, const char *fid, const char *name, const char *category, int width, int height, int rating);
void cmd_add_category(Store *store, History *history, const char *name, const char *theme);
void cmd_add_tag(Store *store, History *history, const char *fid, const char *tag);
void cmd_update_rating(Store *store, History *history, const char *fid, int rating);
void cmd_delete_frame(Store *store, History *history, const char *fid);
void cmd_apply_frame(Store *store, History *history, const char *photo, const char *fid);
void cmd_undo(Store *store, History *history);

/* query */
int frame_matches(const Frame *frame, const char *category, int minRating, const char *tag);
int frame_compare(const Frame *a, const Frame *b);
void cmd_search(Store *store, const char *category, int minRating, const char *tag);
void cmd_catlist(Store *store, const char *category);
void cmd_tagscan(Store *store, const char *tag);
void cmd_photo(Store *store, const char *photo);

/* ranking */
void cmd_rank(Store *store, int k);

/* analytics */
void cmd_stats(Store *store);

#endif
