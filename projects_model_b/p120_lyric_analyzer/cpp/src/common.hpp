#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, Limit, Unknown, Syntax };

class Error {
public:
    explicit Error(Status value) : code(value) {}
    Status code;
};

struct FieldMap {
    std::unordered_map<std::string, std::string> values;
    bool has(const std::string& key) const { return values.find(key) != values.end(); }
};

struct Song {
    std::string sid;
    std::string title;
    std::string artist;
    std::string genre;
    std::string theme;
    i64 bpm = 0;
    std::vector<std::vector<std::string>> lines;
};

struct Stats {
    i64 lines = 0;
    i64 words = 0;
    i64 unique = 0;
    i64 avg_len = 0;
    i64 tone = 0;
    i64 rhyme = 0;
    i64 repeat = 0;
    i64 score = 0;
};

FieldMap parseFields(const std::string& line, std::string& verb, bool& present);
std::string errorCode(Status status);
std::string textArg(const FieldMap& fields, const std::string& name, bool required = true, size_t limit = 32);
i64 intArg(const FieldMap& fields, const std::string& name, i64 low, i64 high,
           bool required = true, i64 fallback = -1);
std::string allowedArg(const FieldMap& fields, const std::string& name,
                       const std::vector<std::string>& allowed, bool required = true);
void rejectUnknown(const FieldMap& fields, std::initializer_list<const char*> allowed);

extern const std::vector<std::string> GENRES;
extern const std::vector<std::string> THEMES;
std::vector<std::vector<std::string>> parseLyrics(const std::string& raw);
Song buildSong(const FieldMap& fields, const Song* base = nullptr);
Song cloneSong(const Song& song);
std::vector<std::string> songWords(const Song& song);

class Registry {
public:
    explicit Registry(size_t max_songs = 256) : capacity(max_songs) {}
    const Song* get(const std::string& sid) const;
    bool has(const std::string& sid) const;
    void put(const Song& song);
    bool remove(const std::string& sid);
    size_t count() const;
    bool full() const;
    std::vector<const Song*> ordered() const;
    size_t genreCount(const std::string& genre) const;
private:
    std::unordered_map<std::string, Song> songs;
    size_t capacity;
};

class Journal {
public:
    explicit Journal(size_t max_entries = 64) : limit(max_entries) {}
    void record(const Song* before, const std::string& sid);
    size_t size() const;
    std::pair<i64, i64> rollback(Registry& registry, i64 steps);
private:
    struct Entry {
        bool has_before = false;
        Song snapshot;
        std::string sid;
    };
    std::deque<Entry> entries;
    size_t limit;
};

class Operations {
public:
    Operations(Registry& store, Journal& history) : registry(store), journal(history) {}
    std::vector<std::string> registerSong(const FieldMap& fields);
    std::vector<std::string> update(const FieldMap& fields);
    std::vector<std::string> remove(const FieldMap& fields);
    std::vector<std::string> rollback(const FieldMap& fields);
private:
    Registry& registry;
    Journal& journal;
};

Stats calculateSong(const Song& song);
i64 metricValue(const Stats& stats, const std::string& name);
std::string renderSong(const Song& song);
std::vector<std::string> renderAnalysis(const Song& song, const Stats& stats);

class Searcher {
public:
    explicit Searcher(const Registry& store) : registry(store) {}
    std::vector<std::string> filter(const FieldMap& fields);
    std::vector<std::string> leaderboard(const FieldMap& fields);
private:
    const Registry& registry;
};

struct DispatchResult {
    std::vector<std::string> lines;
    bool stop = false;
};
DispatchResult dispatch(const std::string& verb, const FieldMap& fields, Operations& operations,
                        Searcher& searcher, const Registry& registry);
int run(std::istream& input);
} // namespace engine
