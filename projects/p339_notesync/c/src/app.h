#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VERS_CAP 8
#define UNDO_CAP 32
#define MAX_NOTES 512
#define MAX_DEVICES 128
#define MAX_ARGS 8
#define ID_LEN 16
#define TITLE_LEN 24
#define BODY_LEN 64
#define TAG_LEN 16

typedef struct {
    int seq;
    char body[BODY_LEN + 1];
} Version;

typedef struct {
    int used;
    char id[ID_LEN + 1];
    char title[TITLE_LEN + 1];
    char body[BODY_LEN + 1];
    char tag[TAG_LEN + 1];
    int rev;
    int mod_seq;
    int vnext;
    int vcount;
    Version versions[VERS_CAP];
} Note;

typedef struct {
    int used;
    char name[ID_LEN + 1];
    int cursor;
} Device;

typedef struct {
    Note notes[MAX_NOTES];
    int note_count;
    Device devices[MAX_DEVICES];
    int device_count;
    int seq;
    int c_create;
    int c_edit;
    int c_tag;
    int c_del;
    int c_restore;
    int c_sync;
    int c_synced;
} State;

typedef struct {
    State state;
} Snapshot;

typedef struct {
    Snapshot *frames;
    int depth;
} History;

void state_init(State *st);
int state_next_seq(State *st);
Note *note_find(State *st, const char *nid);
Note *note_alloc(State *st);
void note_init(Note *note, const char *nid, const char *title, const char *body,
               const char *tag, int stamp);
void note_record(Note *note, const char *body);
int note_find_version(const Note *note, int seq, char *out);
int note_remove(State *st, const char *nid);
void state_snapshot(const State *st, Snapshot *snap);
void state_restore(State *st, const Snapshot *snap);

int history_init(History *hist);
void history_free(History *hist);
void history_push(History *hist, const State *st);
int history_pop(History *hist, State *st);

int tokenize(char *line, char **argv, int max_args);
int is_ascii_digits(const char *text);
int parse_uint(const char *text, int limit, int *out);
int valid_token(const char *text, int limit);
int valid_ident(const char *text, int limit);
void upper_text(char *text);

void cmd_create(State *st, History *hist, char **argv, int argc);
void cmd_edit(State *st, History *hist, char **argv, int argc);
void cmd_tag(State *st, History *hist, char **argv, int argc);
void cmd_del(State *st, History *hist, char **argv, int argc);
void cmd_sync(State *st, char **argv, int argc);
void cmd_hist(State *st, char **argv, int argc);
void cmd_restore(State *st, History *hist, char **argv, int argc);
void cmd_undo(State *st, History *hist, char **argv, int argc);
void cmd_rank(State *st, char **argv, int argc);
void cmd_stats(State *st, char **argv, int argc);

int tag_match(const Note *note, const char *tag);
int collect_notes(State *st, const char *tag, Note **out);
int collect_pending(State *st, int cursor, Note **out);
int score_of(const Note *note);
int rank_notes(State *st, const char *tag, Note **out, int *scores);
int mean_rev(State *st);
int median_rev(State *st);
void dominant_tag(State *st, char *out, int out_size);
int total_revs(State *st);

#endif
