#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 512
#define MAX_PLAYLISTS 64
#define MAX_TRACKS 64
#define MAX_HISTORY 128
#define MAX_TOKENS 16
#define ID_LEN 32
#define WORD_LEN 40

typedef struct {
    char id[ID_LEN];
    char title[WORD_LEN];
    char genre[WORD_LEN];
    char mood[WORD_LEN];
    int energy;
    int dur;
    int pop;
} Song;

typedef struct {
    char id[ID_LEN];
    char name[WORD_LEN];
    char mood[WORD_LEN];
    char genre[WORD_LEN];
    char tracks[MAX_TRACKS][ID_LEN];
    int count;
} Playlist;

typedef struct {
    int op;
    char id[ID_LEN];
    char field[WORD_LEN];
    char old_word[WORD_LEN];
    int old_num;
    Song song;
    char pid[ID_LEN];
    char pl_ids[MAX_PLAYLISTS][ID_LEN];
    int pl_idx[MAX_PLAYLISTS];
    int pl_n;
} HistoryEntry;

typedef struct {
    Song songs[MAX_SONGS];
    Playlist playlists[MAX_PLAYLISTS];
    HistoryEntry history[MAX_HISTORY];
    int song_n;
    int pl_n;
    int hist_n;
} Store;

void store_init(Store *st);
Song *store_song(Store *st, const char *id);
Song *store_add_song(Store *st, const Song *song);
bool store_remove_song(Store *st, const char *id, Song *out_song,
                       char pl_ids[][ID_LEN], int *pl_idx, int *pl_n);
void store_restore_song(Store *st, const Song *song,
                        char pl_ids[][ID_LEN], int *pl_idx, int pl_n);
Playlist *store_playlist(Store *st, const char *pid);
Playlist *store_add_playlist(Store *st, const char *pid, const char *name,
                             const char *mood, const char *genre);
bool store_remove_playlist(Store *st, const char *pid);
void store_set_word(Song *song, const char *field, const char *value);
void store_set_num(Song *song, const char *field, int value);

int split_line(char *line, char *tokens[], int max_tokens);
bool parse_int(const char *text, int *out);
bool valid_id(const char *text);
bool valid_word(const char *text);
bool int_in(const char *text, int low, int high, int *out);

void hist_record(Store *st, const HistoryEntry *entry);
int hist_depth(const Store *st);

void cmd_add(Store *st, int argc, char **argv);
void cmd_upd(Store *st, int argc, char **argv);
void cmd_del(Store *st, int argc, char **argv);
void cmd_gen(Store *st, int argc, char **argv);
void cmd_undo(Store *st, int argc, char **argv);

int song_score(const Song *song);
bool outranks(const Song *left, const Song *right);
bool song_matches(const Song *song, const char *mood, const char *genre);
void rank_songs(Store *st, const char *mood, const char *genre,
                Song *out, int *out_n);

void song_line(const Song *song);
void cmd_list(Store *st, int argc, char **argv);
void cmd_show(Store *st, int argc, char **argv);

int median_duration(int *durations, int n);
const char *top_genre(const Store *st);
void cmd_stats(Store *st, int argc, char **argv);

#endif
