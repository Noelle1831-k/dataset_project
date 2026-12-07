#ifndef VIDEO_EDITOR_COMMON_HPP
#define VIDEO_EDITOR_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
    std::string code;
};

struct Clip {
    std::string id;
    i64 dur = 0;
    i64 quality = 0;
    i64 motion = 0;
    i64 tilt = 0;
    i64 score = 0;
    std::string action;
};

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> pairs;
};

struct FilterOptions {
    i64 qmin = 0;
    i64 qmax = 100;
    i64 dmax = 600000;
    std::string action;
    std::string sort_key = "score";
    bool descending = true;
    i64 limit = 100;
};

extern const std::vector<std::string> ACTIONS;
extern const std::vector<std::string> SORTS;
extern const std::vector<std::string> METRICS;
extern const i64 MAX_JOURNAL;

ParsedLine lex_line(const std::string &line);
i64 lex_int(const std::map<std::string, std::string> &pairs, const std::string &key,
            bool required = true, i64 fallback = 0);
std::string lex_id(const std::map<std::string, std::string> &pairs);
std::string lex_enum(const std::map<std::string, std::string> &pairs,
                     const std::string &key, const std::vector<std::string> &allowed,
                     bool required = true, const std::string &fallback = "");
i64 require_range(i64 value, i64 low, i64 high);
void reject_keys(const std::map<std::string, std::string> &pairs,
                 const std::vector<std::string> &allowed);

i64 score_for(i64 quality, i64 motion, i64 tilt);
std::string action_for(i64 duration, i64 quality, i64 motion, i64 tilt, i64 score);
Clip make_clip(const std::string &cid, i64 duration, i64 quality, i64 motion, i64 tilt);
Clip update_clip(const Clip &clip, std::optional<i64> quality,
                 std::optional<i64> motion, std::optional<i64> tilt);

class ClipRegistry {
public:
    bool has(const std::string &cid) const;
    void add(const Clip &clip);
    Clip *get(const std::string &cid);
    const Clip *get(const std::string &cid) const;
    void replace(const Clip &clip);
    bool drop(const std::string &cid);
    std::vector<Clip> all() const;
    std::vector<Clip> snapshot() const;
    void restore(const std::vector<Clip> &snapshot);
    std::size_t size() const;
private:
    std::map<std::string, Clip> items_;
    i64 add_count_ = 0;
    i64 update_count_ = 0;
    i64 remove_count_ = 0;
};

class JournalLog {
public:
    explicit JournalLog(i64 limit = MAX_JOURNAL);
    void record(const std::vector<Clip> &snapshot);
    std::size_t depth() const;
    std::vector<Clip> undo(i64 steps);
    void clear();
private:
    i64 limit_;
    std::deque<std::vector<Clip>> history_;
};

class OperationEngine {
public:
    explicit OperationEngine(ClipRegistry &registry);
    std::vector<std::string> register_clip(const std::string &cid, i64 duration,
                                           i64 quality, i64 motion, i64 tilt);
    std::vector<std::string> update(const std::string &cid, std::optional<i64> quality,
                                    std::optional<i64> motion, std::optional<i64> tilt);
    std::vector<std::string> remove(const std::string &cid);
    std::vector<std::string> rollback(i64 steps);
private:
    void mark();
    ClipRegistry &registry_;
    JournalLog journal_;
};

std::string clip_row(const Clip &clip);
std::vector<std::string> filter_lines(const std::vector<Clip> &clips,
                                     const FilterOptions &options);
std::vector<std::string> leaderboard(const std::vector<Clip> &clips, i64 limit,
                                    const std::string &metric, bool descending);
bool is_action(const std::string &value);

i64 median_score(const std::vector<i64> &values);
i64 percentile90(const std::vector<i64> &values);
std::string modal_action(const std::vector<Clip> &clips);
std::vector<std::string> report_lines(const std::vector<Clip> &clips);

}  // namespace engine

#endif
