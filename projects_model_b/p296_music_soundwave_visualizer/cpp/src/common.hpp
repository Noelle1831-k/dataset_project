#ifndef P296_COMMON_HPP
#define P296_COMMON_HPP

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, Range, Syntax, Unknown };

struct CliError {
    std::string code;
    explicit CliError(const std::string &value) : code(value) {}
};

struct Pair {
    std::string key;
    std::string value;
};

struct Predicate {
    std::string field;
    std::string op;
    std::string value;
};

struct Track {
    std::string id;
    i64 bpm = 0;
    i64 duration = 0;
    std::string style;
    std::string color;
    i64 zoom = 100;
};

struct View {
    std::string id;
    i64 bpm = 0;
    i64 duration = 0;
    std::string style;
    std::string color;
    i64 zoom = 100;
    i64 score = 0;
    i64 peak = 0;
    i64 energy = 0;
    i64 complexity = 0;
    std::string band;
    i64 low = 0;
    i64 mid = 0;
    i64 high = 0;
};

extern const std::vector<std::string> kStyles;
extern const std::vector<std::string> kColors;

std::vector<std::string> lex_split_line(const std::string &line);
i64 lex_int(const std::string &text, i64 low, i64 high);
std::vector<Pair> lex_assignments(const std::vector<std::string> &tokens);
Predicate lex_predicate(const std::string &token);
bool lex_valid_id(const std::string &track_id);
std::string lex_upper(const std::string &token);

i64 dom_checksum(const std::string &track_id);
Track dom_make_track(const std::string &track_id, i64 bpm, i64 duration,
                     const std::string &style, const std::string &color,
                     i64 zoom);
View dom_visual(const Track &track);

class Registry {
public:
    bool add(const Track &track);
    bool put(const Track &track);
    const Track *find(const std::string &track_id) const;
    bool remove(const std::string &track_id);
    std::size_t count() const;
    std::vector<std::string> ids() const;
    std::vector<Track> all_tracks() const;
    std::vector<Track> snapshot() const;
    void restore(const std::vector<Track> &saved);

private:
    std::vector<Track> items_;
};

class JournalLog {
public:
    void capture(const Registry &repository);
    std::size_t depth() const;
    int rollback(i64 steps, Registry &repository);

private:
    std::vector<std::vector<Track>> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &repository, JournalLog &journal);
    std::string op_register(const std::vector<std::string> &args);
    std::string op_update(const std::vector<std::string> &args);
    std::string op_remove(const std::vector<std::string> &args);
    std::string op_rollback(const std::vector<std::string> &args);

private:
    Registry &repository_;
    JournalLog &journal_;
};

struct Query {
    std::string field;
    std::string op;
    std::string sort;
    std::string order;
    std::string text;
    i64 value = 0;
    i64 limit = 0;
};

Query srch_parse_query(const std::vector<std::string> &args);
bool srch_matches(const View &view, const Query &query);
std::vector<View> srch_select(const Registry &repository, const Query &query);

i64 met_mean(const std::vector<i64> &values);
i64 met_median(const std::vector<i64> &values);
i64 met_percentile(const std::vector<i64> &values, i64 percent);
View met_view(const Track &track);
std::string met_format_row(const View &view);
std::string met_format_track(const View &view);
std::vector<std::string> met_aggregate_lines(const Registry &repository);

}

#endif
