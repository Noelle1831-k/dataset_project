#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_PROJECTS 32
#define MAX_CUES 96
#define MAX_TRANS 4
#define MAX_HISTORY 6
#define MAX_ID 16
#define MAX_LANG 8
#define MAX_TEXT 80
#define MAX_TOKENS 40
#define MAX_LINE 512
#define OUT_LINES 48
#define OUT_WIDTH 320

typedef struct {
    char lang[MAX_LANG + 1];
    char text[MAX_TEXT + 1];
} Translation;

typedef struct {
    int idx;
    int start;
    int end;
    char text[MAX_TEXT + 1];
    int tr_count;
    Translation tr[MAX_TRANS];
} Cue;

typedef struct {
    int next_idx;
    int cue_count;
    Cue cues[MAX_CUES];
} Snapshot;

typedef struct {
    char pid[MAX_ID + 1];
    char src[MAX_LANG + 1];
    char dst[MAX_LANG + 1];
    int duration;
    int next_idx;
    int cue_count;
    Cue cues[MAX_CUES];
    int hist_count;
    Snapshot hist[MAX_HISTORY];
} Project;

typedef struct {
    int count;
    Project projects[MAX_PROJECTS];
} Store;

typedef struct {
    int count;
    char lines[OUT_LINES][OUT_WIDTH];
} Output;

typedef struct {
    char *items[MAX_TOKENS];
    int count;
} Tokens;

/* parser.c */
int tokenize(char *line, Tokens *t);
int valid_id(const char *value);
int valid_lang(const char *value);
int valid_text(const char *value);
const char *parse_uint(const char *token, int low, int high, int *out);
int parse_text(const Tokens *t, int start, char *buf);
void out_init(Output *o);
void out_add(Output *o, const char *fmt, ...);
void out_err(Output *o, const char *code);

/* store.c */
Store *store_init(void);
Project *store_get(Store *s, const char *pid);
Project *store_new(Store *s, const char *pid, const char *src,
                   const char *dst, int duration, const char **err);
Cue *project_find(Project *p, int idx);
Cue *project_add_cue(Project *p, int start, int end, const char *text);
int project_remove_cue(Project *p, int idx);
Translation *cue_translation(Cue *c, const char *lang);
void cue_set_translation(Cue *c, const char *lang, const char *text);

/* mutations.c */
void cmd_new(Store *s, const Tokens *t, Output *o);
void cmd_cue(Store *s, const Tokens *t, Output *o);
void cmd_tr(Store *s, const Tokens *t, Output *o);
void cmd_del(Store *s, const Tokens *t, Output *o);

/* history.c */
void project_record(Project *p);
int project_undo(Project *p);
void cmd_undo(Store *s, const Tokens *t, Output *o);

/* query.c */
void cmd_view(Store *s, const Tokens *t, Output *o);

/* ranking.c */
int text_score(const char *text);
int cue_score(Cue *c, const char *lang);
int rank_cues(Cue **dest, Cue *src, int n, const char *lang, int limit);
Cue *best_cue(Project *p, const char *lang, int *score);

/* analytics.c */
int count_words(const char *text);
void cmd_stats(Store *s, const Tokens *t, Output *o);

/* main.c */
int run_command(Store *s, const Tokens *t, Output *o);

#endif
