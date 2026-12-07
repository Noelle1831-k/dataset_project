#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

const int MAX_SONGS = 50;
const int MAX_CHORDS = 128;
const int MAX_HISTORY = 64;

struct Chord {
    int root;
    std::string quality;
    int beats;
};

struct Song {
    std::string id;
    int key;
    int tempo;
    std::vector<Chord> chords;
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    int position;
    bool has_chord;
    Chord chord;
};

struct Store {
    std::vector<Song> songs;
    std::vector<HistoryEntry> history;
};

struct ChordRow {
    int position;
    int start;
    Chord chord;
};

struct Candidate {
    int root;
    std::string quality;
    int score;
    int matched;
    int missing;
};

extern const std::vector<std::string> QUALITIES;

std::vector<std::string> tokenize(const std::string &line);
bool is_identifier(const std::string &token);
bool parse_int_strict(const std::string &token, int &value);
bool in_range(int value, int low, int high);
int quality_index(const std::string &name);
bool parse_pitch_classes(const std::string &token, std::vector<int> &pitches);
std::string to_upper(const std::string &text);

Store create_store();
Song *find_song(Store &store, const std::string &song_id);
int song_count(const Store &store);
int chord_start(const Song &song, int position);
int append_chord(Song &song, int root, const std::string &quality, int beats);
bool remove_chord(Song &song, int position, Chord &removed);
bool insert_chord(Song &song, int position, const Chord &chord);
int total_beats(const Song &song);
int distinct_root_count(const Song &song);
Chord *find_position(Song &song, int position);

void push_history(Store &store, const HistoryEntry &entry);
void record_song(Store &store, const std::string &song_id);
void record_add(Store &store, const std::string &song_id);
void record_del(Store &store, const std::string &song_id, int position, const Chord &chord);
std::string cmd_undo(Store &store, const std::vector<std::string> &args);

std::string cmd_song(Store &store, const std::vector<std::string> &args);
std::string cmd_add(Store &store, const std::vector<std::string> &args);
std::string cmd_del(Store &store, const std::vector<std::string> &args);
std::string cmd_query(Store &store, const std::vector<std::string> &args);
std::string cmd_detect(Store &store, const std::vector<std::string> &args);
std::string cmd_stats(Store &store, const std::vector<std::string> &args);

Candidate score_candidate(int root, const std::string &quality,
    const std::vector<int> &pitches, int key);
std::vector<Candidate> rank_candidates(const std::vector<int> &pitches, int key);
std::vector<ChordRow> ordered_chords(const Song &song);

#endif
