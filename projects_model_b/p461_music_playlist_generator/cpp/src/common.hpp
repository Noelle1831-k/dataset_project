#pragma once
#include <algorithm>
#include <cstdint>
#include <deque>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct EngineError {
    std::string code;
    explicit EngineError(const std::string& value) : code(value) {}
};

struct Song {
    std::string id;
    std::string title;
    std::string artist;
    std::string genre;
    std::string mood;
    i64 bpm = 0;
    i64 duration = 0;
    i64 energy = 0;
    i64 rating = 0;
    i64 score() const;
    std::string row() const;
};

struct Command {
    std::string name;
    std::vector<std::pair<std::string, std::string>> fields;
    bool has(const std::string& key) const;
    std::string get(const std::string& key) const;
};

bool lex_blank(const std::string& line);
Command lex_parse(const std::string& line);
i64 lex_int(const Command& command, const std::string& key, i64 low, i64 high,
            bool required = false, i64 fallback = 0);
std::string lex_text(const Command& command, const std::string& key, bool required = true);
void lex_enforce(const Command& command, const std::vector<std::string>& allowed,
                 const std::vector<std::string>& required = {});

bool dom_genre(const std::string& value);
bool dom_mood(const std::string& value);
Song dom_checked(const Song& song);
Song dom_edit(const Song& song, const std::string& field, const std::string& value);
Song dom_edit(const Song& song, const std::string& field, i64 value);

class Registry {
public:
    const Song* find(const std::string& id) const;
    bool contains(const std::string& id) const;
    bool put(const Song& song);
    bool erase(const std::string& id, Song& removed);
    std::vector<Song> all() const;
    i64 size() const;
    std::pair<i64, i64> totals() const;
private:
    std::unordered_map<std::string, Song> songs_;
};

struct Change {
    std::string action;
    std::string song_id;
    bool has_before = false;
    Song before;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t capacity = 1000);
    void record(const std::string& action, const std::string& song_id, const Song* before);
    std::size_t remaining() const;
    int replay(Registry& registry, int steps);
private:
    std::deque<Change> changes_;
    std::size_t capacity_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    std::string register_song(const Command& command);
    std::string update_song(const Command& command);
    std::string remove_song(const Command& command);
    std::string rollback(const Command& command);
private:
    Registry& registry_;
    JournalLog& journal_;
};

std::vector<std::string> srch_filter(const Registry& registry, const Command& command);
std::vector<std::string> srch_playlist(const Registry& registry, const Command& command);
std::string met_report(const Registry& registry, const Command& command);
}
