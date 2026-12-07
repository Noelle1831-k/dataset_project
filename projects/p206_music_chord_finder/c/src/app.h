#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 50
#define MAX_CHORDS 128
#define MAX_HISTORY 64
#define MAX_TOKENS 64

typedef struct Chord {
    int root;
    char quality[8];
    int beats;
} Chord;

typedef struct Song {
    char id[17];
    int key;
    int tempo;
    Chord chords[MAX_CHORDS];
    int chord_count;
} Song;

enum EntryKind { ENTRY_SONG, ENTRY_ADD, ENTRY_DEL };

typedef struct HistoryEntry {
    int kind;
    char id[17];
    int position;
    bool has_chord;
    Chord chord;
} HistoryEntry;

typedef struct Store {
    Song songs[MAX_SONGS];
    int song_count;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
} Store;

typedef struct ChordRow {
    int position;
    int start;
    Chord chord;
} ChordRow;

typedef struct Candidate {
    int root;
    char quality[8];
    int score;
    int matched;
    int missing;
} Candidate;

int tokenize(char *line, char **tokens, int max_tokens);
bool is_identifier(const char *token);
bool parse_int_strict(const char *token, int *value);
bool in_range(int value, int low, int high);
int quality_index(const char *name);
int parse_pitch_classes(const char *token, int *pitches);
void upper_in_place(char *text);

void store_init(Store *store);
Song *find_song(Store *store, const char *song_id);
int song_count(const Store *store);
int chord_start(const Song *song, int position);
int append_chord(Song *song, int root, const char *quality, int beats);
bool remove_chord(Song *song, int position, Chord *removed);
bool insert_chord(Song *song, int position, const Chord *chord);
int total_beats(const Song *song);
int distinct_root_count(const Song *song);
Chord *find_position(Song *song, int position);

void push_history(Store *store, const HistoryEntry *entry);
void record_song(Store *store, const char *song_id);
void record_add(Store *store, const char *song_id);
void record_del(Store *store, const char *song_id, int position, const Chord *chord);
void cmd_undo(Store *store, char **args, int argc, char *out, size_t outsz);

void cmd_song(Store *store, char **args, int argc, char *out, size_t outsz);
void cmd_add(Store *store, char **args, int argc, char *out, size_t outsz);
void cmd_del(Store *store, char **args, int argc, char *out, size_t outsz);
void cmd_query(Store *store, char **args, int argc, char *out, size_t outsz);
void cmd_detect(Store *store, char **args, int argc, char *out, size_t outsz);
void cmd_stats(Store *store, char **args, int argc, char *out, size_t outsz);

Candidate score_candidate(int root, const char *quality,
    const int *pitches, int pitch_count, int key);
int rank_candidates(const int *pitches, int pitch_count, int key, Candidate *rows);
int ordered_chords(const Song *song, ChordRow *rows);

#endif
