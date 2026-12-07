#ifndef PHYSICS_APP_H
#define PHYSICS_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_SIZE 33
#define MAX_ENVS 64
#define MAX_BODIES 200
#define MAX_HISTORY 2000
#define MAX_TOKENS 16
#define TOKEN_SIZE 64

typedef struct {
    char id[ID_SIZE];
    long long mass;
    long long x;
    long long y;
    long long vx;
    long long vy;
} Body;

typedef struct {
    long long tick;
    int body_count;
    Body *bodies;
} Snapshot;

typedef struct {
    char id[ID_SIZE];
    long long width;
    long long height;
    long long gravity;
    long long friction;
    long long tick;
    Body bodies[MAX_BODIES];
    int body_count;
    Snapshot history[MAX_HISTORY];
    int history_count;
} Environment;

typedef struct {
    Environment *envs;
    int env_count;
} App;

typedef struct {
    char *data;
    size_t length;
    size_t capacity;
} TextBuffer;

typedef struct {
    char env_id[ID_SIZE];
    long long width;
    long long height;
    long long gravity;
    long long friction;
} EnvArgs;

typedef struct {
    char body_id[ID_SIZE];
    long long mass;
    long long x;
    long long y;
    long long vx;
    long long vy;
} BodyArgs;

typedef struct {
    long long position;
    int direction;
} Reflection;

int split_tokens(const char *line, char tokens[][TOKEN_SIZE], int max_tokens);
const char *parse_i64(const char *text, long long low, long long high,
                      long long *out);
const char *parse_id(const char *text, char out[ID_SIZE]);
const char *parse_env_args(char tokens[][TOKEN_SIZE], int count, EnvArgs *args);
const char *parse_body_args(char tokens[][TOKEN_SIZE], int count,
                            const Environment *env, BodyArgs *args);

void buffer_init(TextBuffer *buffer);
void buffer_free(TextBuffer *buffer);
void buffer_line(TextBuffer *buffer, const char *format, ...);

void app_init(App *app);
void app_free(App *app);
Environment *get_env(App *app, const char *env_id);
Body *get_body(Environment *env, const char *body_id);
int add_body(Environment *env, Body body);
int remove_body(Environment *env, const char *body_id);
int snapshot_environment(Environment *env, Snapshot *snapshot);
void restore_environment(Environment *env, const Snapshot *snapshot);
void free_snapshot(Snapshot *snapshot);
void free_environment(Environment *env);

const char *handle_env_create(char tokens[][TOKEN_SIZE], int count, App *app,
                              TextBuffer *out);
const char *handle_env_delete(char tokens[][TOKEN_SIZE], int count, App *app,
                              TextBuffer *out);
const char *handle_env_show(char tokens[][TOKEN_SIZE], int count, App *app,
                            TextBuffer *out);
const char *handle_body(char tokens[][TOKEN_SIZE], int count, const char *action,
                        App *app, TextBuffer *out);
const char *handle_step(char tokens[][TOKEN_SIZE], int count, App *app,
                        TextBuffer *out);
long long friction_velocity(long long vx, long long friction);
Reflection reflect_position(long long value, long long limit);
void advance_body(Body *body, const Environment *env);

int record_history(Environment *env);
const char *handle_undo(char tokens[][TOKEN_SIZE], int count, App *app,
                        TextBuffer *out);

const char *handle_query(char tokens[][TOKEN_SIZE], int count, const char *mode,
                         App *app, TextBuffer *out);
const char *handle_rank(char tokens[][TOKEN_SIZE], int count, App *app,
                        TextBuffer *out);
const char *handle_stats(char tokens[][TOKEN_SIZE], int count, App *app,
                         TextBuffer *out);

#endif
