#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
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

const int MAX_ID = 16;
const int MAX_TITLE = 40;
const int MAX_WORDS = 200;
const int MAX_SONGS = 12;
const int MAX_HIST = 16;

const char LINE_SEP = '/';
const char WORD_SEP = '_';

typedef std::vector<std::string> Rows;

struct Song {
    std::string sid;
    std::string title;
    std::vector<std::vector<std::string>> lines;

    int words() const;
    int letters() const;
    std::vector<std::string> flatWords() const;
};

struct Store {
    std::map<std::string, Song> songs;

    int size() const;
    bool has(const std::string &sid) const;
    Song *get(const std::string &sid);
    bool put(const Song &song);
    bool remove(const std::string &sid);
    std::vector<std::string> ids() const;
    std::map<std::string, Song> snapshot() const;
    void restore(const std::map<std::string, Song> &saved);
};

struct History {
    std::vector<std::map<std::string, Song>> snaps;

    int depth() const;
    void push(Store &store);
    void drop();
    int undo(Store &store, int steps);
};

Rows splitFields(const std::string &line);
bool parseIntStrict(const std::string &text, long long &value);
bool parseNonneg(const std::string &text, long long &value);
bool validId(const std::string &text);
std::string normalizeWord(const std::string &token);
std::vector<std::vector<std::string>> parseLyrics(const std::string &text);

Rows doLoad(Store &store, History &history, const Rows &args);
Rows doAppend(Store &store, History &history, const Rows &args);
Rows doUpdate(Store &store, History &history, const Rows &args);
Rows doDelete(Store &store, History &history, const Rows &args);
Rows doUndo(Store &store, History &history, const Rows &args);
Rows doList(Store &store, const Rows &args);
Rows doTop(Store &store, const Rows &args);
Rows doRank(Store &store, const Rows &args);
Rows doStats(Store &store, const Rows &args);

std::map<std::string, int> wordCounts(const Song &song);
int sentiment(const Song &song);
std::string theme(const Song &song);
std::string rhymeScheme(const Song &song);
std::string longestWord(const Song &song);
std::vector<std::pair<std::string, int>> topWords(const Song &song, int limit);
std::string statsLine(const Song &song);
int uniquenessBp(const Song &song);

#endif
