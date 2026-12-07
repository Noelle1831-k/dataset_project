#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIDEOS 32
#define MAX_FRAMES 256
#define MAX_HISTORY 16
#define BRIGHT_DELTA 18
#define MOTION_SPIKE 60
#define HUE_DELTA 45

typedef struct Frame {
    int ts;
    int brightness;
    int motion;
    int hue;
} Frame;

typedef struct Video {
    char ident[13];
    char title[21];
    int duration;
    int frame_count;
    Frame frames[MAX_FRAMES];
} Video;

typedef struct Scene {
    int start;
    int end;
    int count;
    int avg_brightness;
    int peak_motion;
    int avg_hue;
} Scene;

typedef struct Snapshot {
    int video_count;
    Video videos[MAX_VIDEOS];
} Snapshot;

typedef struct Store {
    int video_count;
    Video videos[MAX_VIDEOS];
    int history_count;
    Snapshot history[MAX_HISTORY];
} Store;

int tokenize_line(char *line, char **tokens, int capacity);
bool is_ident(const char *text);
bool is_title(const char *text);
bool parse_int(const char *text, long long low, long long high, long long *value);
bool equals_ci(const char *a, const char *b);
void emit_error(const char *code);

int hue_distance(int a, int b);
int build_scenes(const Video *video, Scene *out, int capacity);
Video *find_video(Store *store, const char *ident);
Frame *find_frame(Video *video, int ts);
void take_snapshot(const Store *store, Snapshot *snap);
void restore_snapshot(Store *store, const Snapshot *snap);

void remember(Store *store);
void handle_undo(Store *store, char **args, int argc);

void handle_video(Store *store, char **args, int argc);
void handle_frame(Store *store, char **args, int argc);

int scene_value(const Scene *scene, const char *metric);
void handle_scene(Store *store, char **args, int argc);
void handle_query(Store *store, char **args, int argc);

int video_metric(const Video *video, const char *metric);
void handle_top(Store *store, char **args, int argc);

int median_int(int *values, int count);
void handle_stats(Store *store, char **args, int argc);

void dispatch(Store *store, char **tokens, int count);

#endif
