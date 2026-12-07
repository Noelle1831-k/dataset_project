#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT 60
#define MAX_NAME 16
#define MAX_DURATION 7200000
#define MIN_SIZE 8
#define MAX_SIZE 96
#define INT_LIMIT 1000000000
#define MAX_VIDEOS 64
#define MAX_SEGS 400
#define MAX_HISTORY 32
#define MAX_LINE 1024

#define KIND_VIDEO 0
#define KIND_CAP 1
#define KIND_DROP 2
#define KIND_STYLE 3

typedef struct {
    int sid;
    char vid[MAX_NAME + 1];
    int start;
    int end;
    char text[MAX_TEXT + 1];
} Segment;

typedef struct {
    char vid[MAX_NAME + 1];
    char title[MAX_NAME + 1];
    int duration;
    char font[MAX_NAME + 1];
    int size;
    char color[MAX_NAME + 1];
    Segment segs[MAX_SEGS];
    int seg_count;
} Video;

typedef struct {
    int kind;
    char vid[MAX_NAME + 1];
    int sid;
    Segment seg;
    char font[MAX_NAME + 1];
    int size;
    char color[MAX_NAME + 1];
} HistoryEntry;

typedef struct {
    Video videos[MAX_VIDEOS];
    int video_count;
    int next_sid;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
    int seg_total;
} Store;

char *trim_line(char *text);
int split_tokens(char *text, char **out, int max);
int split_head(char *text, int count, char **out, int max);
char *token_rest(char *text, int skip);
int parse_int(const char *token, int *out);
int parse_name(const char *token, char *out);
int parse_style_token(const char *token, char *out);
int parse_range(const char *a, const char *b, int limit, int *start, int *end);
int parse_duration(const char *token, int *out);
int clean_text(const char *raw, char *out);

void store_init(Store *st);
Video *get_video(Store *st, const char *vid);
Video *add_video(Store *st, const char *vid, const char *title, int duration);
int insert_segment(Store *st, const Segment *seg);
int remove_segment(Store *st, int sid, Segment *out);
int drop_video(Store *st, const char *vid);
int sorted_segments(const Video *video, Segment *out, int max);

void push_video(Store *st, const char *vid);
void push_cap(Store *st, int sid);
void push_drop(Store *st, const Segment *seg);
void push_style(Store *st, const char *vid, const char *font, int size,
                const char *color);
void handle_undo(Store *st);

void handle_video(Store *st, const char *rest);
void handle_cap(Store *st, const char *rest);
void handle_drop(Store *st, const char *rest);
void handle_style(Store *st, const char *rest);

int ordered_segments(Store *st, const char *vid, Segment *out, int max);
void print_segments(const Segment *segs, int count);
void handle_list(Store *st, const char *rest);
void handle_find(Store *st, const char *rest);

int word_count(const char *text);
int segment_score(const Segment *seg);
void handle_rank(Store *st, const char *rest);

void timestamp(int ms, int comma, char *out, int cap);
int median_of(int *values, int count);
int overlap_pairs(const Segment *segs, int count);
void handle_stats(Store *st, const char *rest);
void handle_export(Store *st, const char *rest);

#endif
