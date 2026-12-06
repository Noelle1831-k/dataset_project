#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 16
#define TOKEN_LEN 48
#define NAME_LEN 33
#define KIND_LEN 12

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

typedef struct {
    int sid;
    char action[NAME_LEN];
    char obj[NAME_LEN];
    int count;
    int start;
    int end;
} Segment;

typedef struct {
    char vid[NAME_LEN];
    char camera[NAME_LEN];
    char kind[KIND_LEN];
    long long duration;
    Segment *segs;
    int seg_count;
    int seg_cap;
    long long moves;
    long long path;
    long long posx;
    long long posy;
} Video;

typedef struct {
    char kind[KIND_LEN];
    char vid[NAME_LEN];
    int existed;
    int has_snapshot;
    Video snapshot;
} HistoryEntry;

typedef struct {
    Video **videos;
    int count;
    int cap;
    HistoryEntry *history;
    int hist_count;
    int hist_cap;
    int next_sid;
} Store;

/* parser.c */
void tokenize_line(const char *line, Tokens *out);
int is_blank_line(const char *line);
int parse_int(const char *tok, long long *out);
int parse_range(const char *tok, long long lo, long long hi, long long *out);
int valid_name(const char *tok);
const char *parse_kind(const char *tok);
const char *parse_scope(const char *tok);

/* store.c */
void store_init(Store *st);
Video *store_find(Store *st, const char *vid);
int store_exists(Store *st, const char *vid);
void store_insert(Store *st, const Video *video);
int store_remove(Store *st, const char *vid);
void clone_video(const Video *src, Video *dst);
void video_free(Video *video);
void make_video(Video *video, const char *vid, const char *camera, const char *kind, long long duration);
void video_push_seg(Video *video, const Segment *seg);
long long total_objects(const Video *video);
int segment_count(const Video *video);

/* history.c */
void record_mutation(Store *st, const char *kind, const char *vid, int existed, const Video *snapshot);
long long apply_undo(Store *st, long long n);
long long history_size(const Store *st);
const char *peek_action(const Store *st);
long long count_actions(const Store *st, const char *kind);

/* mutations.c */
int dispatch_mutation(Store *st, const Tokens *tokens);

/* query.c */
int segment_cmp(const void *left, const void *right);
void sort_segments(Segment *segs, int count);
void format_segment(const Segment *seg, char *out, size_t cap);
void handle_list(Store *st, const Tokens *tokens);

/* ranking.c */
int rank_cmp(const void *left, const void *right);
int video_selected(const Video *video, const char *kind);
void handle_rank(Store *st, const Tokens *tokens);

/* analytics.c */
long long integer_mean(long long total, long long count);
long long lower_median(const long long *durations, int count);
void summarize(Video **videos, int count, long long *out);
void handle_stats(Store *st, const Tokens *tokens);

#endif
