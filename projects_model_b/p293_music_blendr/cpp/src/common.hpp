#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

inline constexpr i64 BPM_MIN = 40;
inline constexpr i64 BPM_MAX = 300;
inline constexpr i64 GAIN_MIN = 0;
inline constexpr i64 GAIN_MAX = 2000;
inline constexpr i64 FADE_MAX = 1000;

enum class Status { Ok, BadArg, NotFound, Empty, Exists, Syntax };

struct Track {
    std::string id;
    i64 bpm = 0;
    i64 gain = 0;
    i64 beats = 0;
};

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> args;
    Status status = Status::Ok;
    bool stop = false;
};

struct RankRow {
    std::size_t position = 0;
    Track track;
    i64 value = 0;
};

i64 dom_clamp(i64 value, i64 low, i64 high);
i64 dom_energy(const Track &track);
Track dom_make_track(std::string id, i64 bpm, i64 gain, i64 beats);
Track dom_blend_track(std::string id, const Track &left, const Track &right,
                      i64 fade, i64 shift);

ParsedLine lex_parse_line(const std::string &line);
bool lex_valid_id(const std::string &value);
bool lex_parse_int(const std::string &text, i64 &out);
bool lex_int_arg(const std::map<std::string, std::string> &args,
                 const std::string &key, i64 low, i64 high, i64 &out);

class Registry {
  public:
    bool contains(const std::string &id) const;
    const Track *find(const std::string &id) const;
    void put(const Track &track);
    bool remove(const std::string &id);
    std::size_t count() const;
    std::vector<Track> all() const;
    std::map<std::string, Track> export_state() const;
    void restore_state(const std::map<std::string, Track> &state);
  private:
    std::map<std::string, Track> items_;
};

class Journal {
  public:
    explicit Journal(std::size_t limit = 100);
    void checkpoint(const Registry &registry);
    std::size_t depth() const;
    std::size_t rollback(Registry &registry, std::size_t steps);
  private:
    std::size_t limit_;
    std::deque<std::map<std::string, Track>> states_;
};

i64 met_metric_value(const Track &track, const std::string &metric);
std::string met_status_name(Status status);
std::string met_summary_line(const std::vector<Track> &tracks);
std::string met_track_line(const Track &track);
std::string met_action_line(const std::string &action, const Track &track);
std::string met_rank_line(const RankRow &row);

std::vector<RankRow> srch_rank_tracks(const std::vector<Track> &tracks,
                                      const std::string &metric,
                                      std::size_t limit);
std::vector<Track> srch_select_energy(const std::vector<Track> &tracks,
                                      i64 minimum);

class OperationEngine {
  public:
    std::vector<std::string> load(const std::map<std::string, std::string> &args);
    std::vector<std::string> update(const std::map<std::string, std::string> &args);
    std::vector<std::string> remove(const std::map<std::string, std::string> &args);
    std::vector<std::string> blend(const std::map<std::string, std::string> &args);
    std::vector<std::string> rollback(const std::map<std::string, std::string> &args);
    std::vector<std::string> inspect(const std::map<std::string, std::string> &args);
    std::vector<std::string> leaderboard(const std::map<std::string, std::string> &args);
  private:
    Registry registry_;
    Journal journal_;
};
}  // namespace engine
