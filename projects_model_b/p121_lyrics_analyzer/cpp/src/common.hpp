#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Pairs = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct EngineError {
    std::string code;
    explicit EngineError(const std::string &value) : code(value) {}
};

struct Line {
    bool empty;
    std::string command;
    std::string rest;
};

Line split_command(const std::string &line);
std::string trim(const std::string &text);
std::string lower_text(const std::string &text);
std::string upper_text(const std::string &text);

struct Pair {
    std::string key;
    std::string value;
    std::string rest;
};

Pair take_pair(const std::string &rest);
Pairs split_pairs(const std::string &rest);
i64 parse_int(const std::string &text);
Status decode_int(const std::string &text, i64 &out);
void tokenize_words(const std::string &text, std::vector<std::string> &tokens, i64 &letters);

inline const std::vector<std::string> GENRES = {
    "pop", "rock", "rap", "folk", "jazz", "electronic", "classical", "metal"};
inline const std::string STATUS_ACTIVE = "ACTIVE";
inline const std::string STATUS_ARCHIVED = "ARCHIVED";
inline const std::vector<std::string> STATUSES = {STATUS_ACTIVE, STATUS_ARCHIVED};
inline const std::vector<std::string> UPDATE_FIELDS = {"title", "genre", "bpm", "status"};
inline const std::set<std::string> POSITIVE_WORDS = {
    "love", "joy", "light", "smile", "dream", "bright", "warm", "free", "hope", "sun",
    "gold", "shine"};
inline const std::set<std::string> NEGATIVE_WORDS = {
    "pain", "cry", "cold", "dark", "lost", "fear", "hate", "break", "alone", "rain",
    "shadow"};
inline const std::vector<std::pair<std::string, std::set<std::string>>> THEME_WORDS = {
    {"LOVE", {"love", "heart", "baby", "kiss", "stay"}},
    {"NIGHT", {"night", "dark", "shadow", "cold", "moon"}},
    {"ANTHEM", {"fire", "burn", "rise", "fight", "loud"}}};
inline constexpr i64 BPM_MIN = 20;
inline constexpr i64 BPM_MAX = 300;

bool is_valid_id(const std::string &text);
bool is_valid_title(const std::string &text);
bool is_valid_genre(const std::string &text);
bool is_valid_status(const std::string &text);
bool is_valid_bpm(i64 value);

struct Song {
    std::string sid;
    std::string title;
    std::string genre;
    i64 bpm = 0;
    std::string status = STATUS_ACTIVE;
    i64 lines = 0;
    i64 words = 0;
    i64 letters = 0;
    i64 pos = 0;
    i64 neg = 0;
    i64 rhymes = 0;
    std::string suffix;
    std::map<std::string, i64> freq;
};

Song make_song(const std::string &sid, const std::string &title,
               const std::string &genre, i64 bpm);
bool append_line(Song &song, const std::vector<std::string> &tokens, i64 letters);

class Repository {
public:
    bool add(const Song &song);
    Song *find(const std::string &sid);
    const Song *find(const std::string &sid) const;
    bool remove(const std::string &sid);
    std::size_t count() const;
    std::vector<std::string> ids() const;
    std::vector<const Song *> values() const;
    Repository snapshot() const;
    const std::map<std::string, Song> &items() const;

private:
    std::map<std::string, Song> songs_;
};

class Journal {
public:
    static constexpr std::size_t LIMIT = 64;
    void record(const Repository &repo);
    std::size_t depth() const;
    bool rollback(std::size_t steps, Repository &out);

private:
    std::deque<Repository> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Repository &repo, Journal &journal);
    std::vector<std::string> handle_register(const std::string &rest);
    std::vector<std::string> handle_line(const std::string &rest);
    std::vector<std::string> handle_update(const std::string &rest);
    std::vector<std::string> handle_remove(const std::string &rest);
    std::vector<std::string> handle_report(const std::string &rest);
    std::vector<std::string> handle_rollback(const std::string &rest);

private:
    void record();
    Repository &repo_;
    Journal &journal_;
};

struct Filters {
    bool has_genre = false;
    std::string genre;
    bool has_status = false;
    std::string status;
    bool has_min_bpm = false;
    i64 min_bpm = 0;
};

Filters build_filters(const Pairs &pairs);
bool matches(const Song &song, const Filters &filters);
std::vector<const Song *> select(const Repository &repo, const Filters &filters);
std::vector<std::pair<i64, std::string>> rank(const std::vector<const Song *> &songs,
                                              const std::string &metric, std::size_t top);
std::vector<std::string> leaderboard(const Repository &repo, const Pairs &pairs);

inline const std::vector<std::string> METRICS = {
    "words", "unique", "avg_len", "lexical", "sentiment", "rhyme", "repetition", "lines"};

struct Metrics {
    i64 lines = 0;
    i64 words = 0;
    i64 unique = 0;
    i64 avg_len = 0;
    i64 lexical = 0;
    i64 sentiment = 0;
    i64 rhyme = 0;
    i64 repetition = 0;
};

i64 ratio_bp(i64 numerator, i64 denominator);
i64 sentiment_bp(const Song &song);
std::string dominant_word(const Song &song);
std::string theme_of(const Song &song);
Metrics compute_metrics(const Song &song);
i64 metric_value(const Song &song, const std::string &metric);
std::string render_report(const Song &song);
std::vector<std::string> render_leaderboard(
    const std::string &metric,
    const std::vector<std::pair<i64, std::string>> &ranked);

}  // namespace engine
