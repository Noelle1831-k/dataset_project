#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_MOTIFS 1000
#define MAX_PANELS 16
#define MAX_SLOTS 128
#define JOURNAL_DEPTH 32
#define MAX_TOKENS 16
#define MAX_WORD 24
#define MAX_CMD 12
#define MAX_ABS_INT 1000000000000000LL
#define MIN_INK 0
#define MAX_INK 999
#define MIN_SCALE 1
#define MAX_SCALE 400
#define MIN_SIDE 1
#define MAX_SIDE 999
#define LINE_MAX_LEN 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_SYNTAX,
    ST_UNKNOWN,
    ST_EXISTS,
    ST_NO_MOTIF,
    ST_NO_PANEL,
    ST_NO_SLOT,
    ST_NO_HISTORY,
    ST_LIMIT,
    ST_EMPTY,
    ST_STOP
} StatusCode;

typedef struct {
    char ident[MAX_WORD + 1];
    char kind[9];
    int width;
    int height;
    int ink;
    int area;
} Motif;

typedef struct {
    int slot;
    char motif[MAX_WORD + 1];
    int x;
    int y;
    int scale;
    int ink;
    int width;
    int height;
} Placement;

typedef struct {
    char name[MAX_WORD + 1];
    int width;
    int height;
    int next_slot;
    int count;
    int index;
    Placement placements[MAX_SLOTS];
} Panel;

typedef struct {
    Motif motifs[MAX_MOTIFS];
    int motif_count;
    Panel panels[MAX_PANELS];
    int panel_count;
    int64_t defines;
    int64_t frames;
    int64_t applies;
    int64_t customizes;
    int64_t removes;
    int64_t rollbacks;
} Registry;

typedef struct {
    int next_slot;
    int count;
    Placement placements[MAX_SLOTS];
} Snapshot;

typedef struct {
    Snapshot stack[JOURNAL_DEPTH];
    int count;
} PanelJournal;

typedef struct {
    PanelJournal entries[MAX_PANELS];
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Engine;

const char *st_name(StatusCode code);

int lex_split(char *line, char *tokens[], int cap);
StatusCode lex_word(const char *token, int limit, const char **out);
StatusCode lex_command(const char *token, char out[MAX_CMD + 1]);
StatusCode lex_int(const char *token, int64_t *out);
StatusCode lex_int_in(const char *token, int64_t low, int64_t high, int64_t *out);
StatusCode lex_expect(int count, int low, int high);

int dom_effective(int base, int scale);
int dom_fits(int panel_w, int panel_h, int x, int y, int eff_w, int eff_h);
int dom_known_kind(const char *kind);
int64_t dom_area_bps(const Placement *placement);
int64_t dom_panel_area(const Panel *panel);

void reg_init(Registry *reg);
StatusCode reg_add_motif(Registry *reg, const Motif *motif, Motif **out);
StatusCode reg_get_motif(Registry *reg, const char *ident, Motif **out);
StatusCode reg_add_panel(Registry *reg, const char *name, int width, int height,
                         Panel **out);
StatusCode reg_get_panel(Registry *reg, const char *name, Panel **out);
int reg_slot_index(const Panel *panel, int slot, StatusCode *status);
int reg_library(const Registry *reg, Motif *out, int cap);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Panel *panel);
int jrn_levels(const Journal *journal, int panel_index);
StatusCode jrn_rollback(Journal *journal, Panel *panel, int steps);

int srch_filter(Motif *motifs, int count, const char *kind, int low, int high);
void srch_top_placements(const Placement *placements, int count, int top_k,
                         Placement *out, int *out_count);

const char *met_density(int64_t coverage);
int64_t met_total(const Placement *placements, int count);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(int64_t *values, int count);
int met_outliers(const int64_t *values, int count, int64_t mean);
void met_render_motif(char *buffer, size_t cap, const Motif *motif);
void met_report(const Panel *panel, int top_k);

StatusCode ops_dispatch(Engine *engine, char *line);

#endif
