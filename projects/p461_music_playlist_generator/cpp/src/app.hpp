#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <utility>
#include <algorithm>

const int MAX_SONGS = 512;
const int MAX_PLAYLISTS = 64;
const int MAX_TRACKS = 64;
const int MAX_HISTORY = 128;

struct Song {
    std::string id;
    std::string title;
    std::string genre;
    std::string mood;
    int energy = 0;
    int dur = 0;
    int pop = 0;
};

struct Playlist {
    std::string id;
    std::string name;
    std::string mood;
    std::string genre;
    std::vector<std::string> tracks;
};

struct HistoryEntry {
    std::string op;
    std::string id;
    std::string field;
    std::string old_word;
    int old_num = 0;
    bool numeric = false;
    Song song;
    std::string pid;
    std::vector<std::pair<std::string, int> > placements;
};

struct Store {
    std::map<std::string, Song> songs;
    std::map<std::string, Playlist> playlists;
    std::vector<HistoryEntry> history;
};

bool tokenize_line(const std::string &line, std::vector<std::string> &tokens);
bool parse_int(const std::string &text, int &out);
bool valid_id(const std::string &text);
bool valid_word(const std::string &text);
bool int_in(const std::string &text, int low, int high, int &out);

bool add_song(Store &store, const Song &song);
Song *get_song(Store &store, const std::string &sid);
bool remove_song(Store &store, const std::string &sid, Song &out_song,
                 std::vector<std::pair<std::string, int> > &placements);
void restore_song(Store &store, const Song &song,
                  const std::vector<std::pair<std::string, int> > &placements);
bool add_playlist(Store &store, const Playlist &playlist);
Playlist *get_playlist(Store &store, const std::string &pid);
bool remove_playlist(Store &store, const std::string &pid);
void set_word_field(Song &song, const std::string &field, const std::string &value);
void set_num_field(Song &song, const std::string &field, int value);

void hist_record(Store &store, const HistoryEntry &entry);
size_t hist_depth(const Store &store);

std::string cmd_add(Store &store, const std::vector<std::string> &args);
std::string cmd_upd(Store &store, const std::vector<std::string> &args);
std::string cmd_del(Store &store, const std::vector<std::string> &args);
std::string cmd_gen(Store &store, const std::vector<std::string> &args);
std::string cmd_undo(Store &store, const std::vector<std::string> &args);

int song_score(const Song &song);
bool outranks(const Song &left, const Song &right);
bool matches(const Song &song, const std::string &mood, const std::string &genre);
std::vector<Song> rank_songs(const std::vector<Song> &songs,
                             const std::string &mood, const std::string &genre);

std::string song_line(const Song &song);
std::string cmd_list(Store &store, const std::vector<std::string> &args);
std::string cmd_show(Store &store, const std::vector<std::string> &args);

int median_duration(std::vector<int> durations);
std::string top_genre(const std::vector<Song> &songs);
std::string cmd_stats(Store &store, const std::vector<std::string> &args);

#endif
