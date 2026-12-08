#ifndef MELODY_COMMON_HPP
#define MELODY_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <exception>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Fault {
    std::string code;
};

struct Note {
    std::string name;
    int midi;
    int dur;
    int vel;
};

struct Track {
    std::string ident;
    std::string style;
    std::string instrument;
    int tempo;
    std::vector<Note> notes;
};

struct Token {
    std::string key;
    std::string value;
};

struct Decoded {
    std::string command;
    std::vector<Token> fields;
};

struct Pitch {
    int midi;
    std::string canonical;
};

bool has_key(const Args& args, const std::string& key);
Decoded split_line(const std::string& line);
Args decode_fields(const std::vector<Token>& fields);
i64 parse_int(const Args& args, const std::string& key, bool required,
              i64 fallback, i64 low, i64 high);
std::string parse_id(const Args& args);
Pitch decode_pitch(const std::string& text);

std::string normalize_style(const std::string& text);
std::string normalize_instrument(const std::string& text);
Track build_track(const std::string& ident, const std::string& style,
                  const std::string& instrument, i64 tempo);
Note build_note(const std::string& name, int dur, int vel);
i64 track_beats(const Track& track);
i64 track_velocity(const Track& track);
std::pair<int, int> pitch_bounds(const Track& track);
Track clone_track(const Track& track);

class Registry {
public:
    void create(const Track& track);
    Track *get(const std::string& ident);
    const Track *get(const std::string& ident) const;
    void replace(const Track& track);
    bool exists(const std::string& ident) const;
    std::size_t size() const;
    std::vector<Track> ordered() const;
    i64 note_total() const;
    i64 beat_total() const;
    std::map<std::string, i64> style_counts() const;

private:
    std::unordered_map<std::string, Track> tracks_;
};

class Journal {
public:
    void capture(const Track& track);
    bool can_rollback(const std::string& ident) const;
    bool rollback(const std::string& ident, Track& restored);
    std::size_t depth(const std::string& ident) const;
    i64 total_captures() const;

private:
    static const std::size_t kLimit = 128;
    std::unordered_map<std::string, std::deque<Track>> stacks_;
    i64 captures_ = 0;
};

class OperationEngine {
public:
    std::vector<std::string> register_track(const Args& args);
    std::vector<std::string> append_note(const Args& args);
    std::vector<std::string> update_note(const Args& args);
    std::vector<std::string> remove_notes(const Args& args);
    std::vector<std::string> rollback_track(const Args& args);
    const Registry& repository() const { return registry_; }

private:
    Registry registry_;
    Journal journal_;
};

Track *require_track(Registry& registry, const std::string& ident);
const Track *require_track(const Registry& registry, const std::string& ident);
i64 average_duration_bp(const Track& track);
i64 velocity_average(const Track& track);
std::vector<std::string> query_tracks(const Args& args,
                                      const std::vector<Track>& tracks);
std::vector<std::string> leaderboard(const Args& args,
                                     const std::vector<Track>& tracks);
std::string report_track(const Track& track);
std::map<std::string, i64> collection_rollup(const Registry& registry);

}  // namespace engine

#endif
