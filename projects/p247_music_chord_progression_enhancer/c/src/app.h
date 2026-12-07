#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROGS 64
#define MAX_CHORDS 32
#define BASS_MAX 3
#define MAX_ID_LEN 16
#define MAX_HISTORY 4096
#define CADENCE_AUTHENTIC 100
#define CADENCE_PLAGAL 60
#define CADENCE_DECEPTIVE 35
#define SPLIT_CAP 48

typedef struct {
    int deg;
    int minor;
    int ext;
    int bass;
} Chord;

typedef struct {
    int used;
    char id[MAX_ID_LEN + 1];
    char key[4];
    char mode[8];
    int n;
    Chord chords[MAX_CHORDS];
} Prog;

typedef struct {
    int kind;
    char id[MAX_ID_LEN + 1];
    int n;
    Chord chords[MAX_CHORDS];
} HistEntry;

typedef struct {
    Prog progs[MAX_PROGS];
    int count;
    HistEntry hist[MAX_HISTORY];
    int hist_count;
} App;

int parse_int(const char *tok, int *out);
int valid_id(const char *tok);
int parse_key(const char *tok);
int parse_mode(const char *tok);
int parse_chord(const char *tok, Chord *out);
void render_chord(const Chord *ch, char *buf, size_t cap);
int split_chords(const char *tok, Chord *out, int cap, int *count);
int ext_weight(int ext);

int store_count(App *app);
int store_exists(App *app, const char *pid);
Prog *store_get(App *app, const char *pid);
int store_create(App *app, const char *pid, const char *key, const char *mode,
                 const Chord *chords, int n);
int store_set_chords(App *app, const char *pid, const Chord *chords, int n);
int store_remove(App *app, const char *pid);
int store_ids(App *app, char ids[][MAX_ID_LEN + 1], int cap);
int store_total_chords(App *app);
int store_longest(App *app);

void hist_record_load(App *app, const char *pid);
void hist_record_edit(App *app, const char *pid, const Chord *chords, int n);
void hist_undo(App *app);

void op_load(App *app, char **args, int nargs);
void op_add(App *app, char **args, int nargs);
void op_set(App *app, char **args, int nargs);
void op_del(App *app, char **args, int nargs);

const int *base_table(const char *mode);
int diatonic_minor(const char *mode, int deg);
const char *func_class(int deg);
int chord_tension(const Chord *ch, const char *mode);
int progression_tension(const Prog *prog);
void op_show(App *app, char **args, int nargs);

void op_rank(App *app, char **args, int nargs);
void op_suggest(App *app, char **args, int nargs);

int cadence_bonus(const Chord *chords, int n);
int unique_degrees(const Chord *chords, int n);
void func_counts(const Chord *chords, int n, int *out);
int progression_score(const Prog *prog);
void op_analyze(App *app, char **args, int nargs);
void op_stats(App *app, char **args, int nargs);

#endif
