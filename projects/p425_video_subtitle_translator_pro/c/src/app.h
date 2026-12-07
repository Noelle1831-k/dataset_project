#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIDEOS 32
#define MAX_CUES 256
#define MAX_HISTORY 64
#define MAX_TOKENS 300
#define MAX_TEXT 120
#define MAX_TRANS 512

#define STATUS_RAW 0
#define STATUS_AUTO 1
#define STATUS_MANUAL 2

typedef struct {
    int index;
    int start;
    int end;
    char text[MAX_TEXT + 1];
    char trans[MAX_TRANS];
    int status;
} Cue;

typedef struct {
    int index;
    int start;
    int end;
    char text[MAX_TEXT + 1];
    char trans[MAX_TRANS];
    int status;
} Snap;

typedef struct {
    char vid[20];
    char src[8];
    char dst[8];
    int dur;
    int count;
    Cue cues[MAX_CUES];
} Video;

typedef struct {
    char op[8];
    char vid[20];
    int before_count;
    int after_count;
    Snap *before;
    Snap *after;
} Record;

typedef struct {
    Video *videos;
    int video_count;
    Record records[MAX_HISTORY];
    int record_count;
} AppState;

int is_digit(char ch);
int tokenize(char *line, char **tokens, int max_tokens);
int parse_int(const char *tok, long long *out);
int parse_index(const char *tok, int *out);
int valid_id(const char *tok);
int valid_lang(const char *tok);
int valid_text(const char *text);
int join_text(char **tokens, int start, int ntok, char *out);

void copy_str(char *dst, size_t cap, const char *src);
const char *status_name(int status);
Video *lookup_video(AppState *state, const char *vid);
Video *create_video(AppState *state, const char *vid, const char *src, const char *dst, int dur);
Cue *find_cue(Video *video, int index);
int insert_cue(Video *video, const Cue *cue);
int remove_cue(Video *video, int index);
void make_snap(const Cue *cue, Snap *snap);
void restore_snap(Video *video, const Snap *snap);
int sort_cues(Video *video, Cue **out);

int hash_word(const char *word);
void translate_text(const char *text, const char *dst, char *out);
void do_setup(AppState *state, char **args, int nargs);
void do_add(AppState *state, char **args, int nargs);
void do_trans(AppState *state, char **args, int nargs);
void do_edit(AppState *state, char **args, int nargs);
void do_del(AppState *state, char **args, int nargs);
void do_auto(AppState *state, char **args, int nargs);

void push_record(AppState *state, Record *record);
int undo_video(AppState *state, const char *vid, char *op, int *affected);

void print_cue(const Cue *cue);
void do_query(AppState *state, char **args, int nargs);

int cue_chars(const Cue *cue);
int cue_risk(const Cue *cue);
void do_rank(AppState *state, char **args, int nargs);

void fmt_time(int ms, int comma, char *out);
void do_stats(AppState *state, char **args, int nargs);
void do_export(AppState *state, char **args, int nargs);

void do_undo(AppState *state, char **args, int nargs);
void dispatch(AppState *state, char **tokens, int ntok);
int run_cli(void);

#endif
