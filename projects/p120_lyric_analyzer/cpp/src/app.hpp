#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

const int MAX_SONGS = 100;
const int MAX_LINES = 128;
const int MAX_TEXT = 1024;
const int MAX_GENRE = 32;
const int INT_LIMIT = 2147483647;

struct Song {
    std::string song_id;
    std::string genre;
    std::vector<std::string> lines;
};

struct Store {
    std::vector<Song> songs;

    Song *find(const std::string &song_id);
    Song *create(const std::string &song_id, const std::string &genre);
    bool drop(const std::string &song_id);
    int add_line(Song &song, const std::string &text);
    bool set_line(Song &song, int index, const std::string &text);
    bool insert_line(Song &song, int index, const std::string &text);
    std::string delete_line(Song &song, int index);
    bool pop_last(Song &song);
};

struct Action {
    std::string kind;
    std::string song_id;
    int index;
    std::string old_text;
};

struct History {
    std::vector<Action> actions;

    void record(const std::string &kind, const std::string &song_id,
                int index = 0, const std::string &old_text = "");
    bool empty() const;
    std::string undo(Store &store);
};

using WordPair = std::pair<std::string, int>;

namespace parser {
std::vector<std::string> split_fields(const std::string &line);
std::string upper_ascii(const std::string &value);
std::string normalize_token(const std::string &raw);
std::vector<std::string> normalize_words(const std::vector<std::string> &parts);
std::string join_words(const std::vector<std::string> &words);
bool parse_integer(const std::string &token, int &value);
bool positive_int(const std::string &token, int &value);
bool valid_id(const std::string &value);
}

namespace mutations {
std::string create_song(Store &store, History &history, const std::vector<std::string> &args);
std::string add_line(Store &store, History &history, const std::vector<std::string> &args);
std::string update_line(Store &store, History &history, const std::vector<std::string> &args);
std::string remove_line(Store &store, History &history, const std::vector<std::string> &args);
}

namespace query {
bool matches(const std::string &text, const std::string *keyword);
std::vector<std::string> show(Store &store, const std::vector<std::string> &args);
}

namespace ranking {
std::map<std::string, int> collect(const Song &song);
int total_words(const Song &song);
std::vector<WordPair> ordered_pairs(const Song &song);
std::vector<WordPair> top_words(const Song &song, int limit);
}

namespace analytics {
int median_length(const Song &song);
int score_sentiment(const Song &song);
char scheme_label(int index);
std::string rhyme_scheme(const Song &song);
std::vector<std::string> build_report(const Song &song, int limit);
}

#endif
