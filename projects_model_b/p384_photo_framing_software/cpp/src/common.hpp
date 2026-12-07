#ifndef FRAMING_COMMON_HPP
#define FRAMING_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <exception>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
struct Frame;
using FrameMap = std::unordered_map<std::string, Frame>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
    Status status;
    std::string code;
};

struct Frame {
    std::string frame_id;
    std::string style;
    int width;
    int border;
    std::string effect;
    i64 score() const;
    std::string row() const;
    Frame with_field(const std::string& key, const std::string& value) const;
};

extern const std::vector<std::string> STYLES;
extern const std::vector<std::string> EFFECTS;

bool contains_name(const std::vector<std::string>& names, const std::string& value);
i64 style_bonus(const std::string& style);
i64 effect_bonus(const std::string& effect);
Frame build_frame(const std::string& id, const std::string& style, int width,
                  int border, const std::string& effect);
std::vector<Frame> sort_frames(const std::vector<Frame>& frames, const std::string& key);

struct FilterClauses {
    bool has_style = false;
    bool has_effect = false;
    bool has_min_width = false;
    bool has_max_width = false;
    bool has_min_score = false;
    bool has_max_score = false;
    bool has_limit = false;
    std::string style;
    std::string effect;
    int min_width = 0;
    int max_width = 2000;
    i64 min_score = 0;
    i64 max_score = 100000;
    int limit = 0;
    std::string sort_key = "score";
};

std::vector<std::string> tokenize(const std::string& line);
std::string decode_id(const std::string& token);
int decode_int(const std::string& token, int low, int high);
i64 decode_score(const std::string& token, i64 low, i64 high);
std::string decode_choice(const std::string& token, const std::vector<std::string>& names);
std::vector<std::pair<std::string, std::string>> split_pairs(const std::vector<std::string>& tokens);
FilterClauses decode_filter_clauses(const std::vector<std::string>& tokens);

class Registry {
public:
    int count() const;
    bool contains(const std::string& id) const;
    Frame get(const std::string& id) const;
    void add(const Frame& frame);
    void replace(const Frame& frame);
    void remove(const std::string& id);
    std::vector<Frame> all_frames() const;
    FrameMap snapshot() const;
    void restore(const FrameMap& saved);
    i64 additions() const;
    i64 removals() const;

private:
    FrameMap frames_;
    i64 additions_ = 0;
    i64 removals_ = 0;
};

class Journal {
public:
    std::size_t depth() const;
    i64 revision() const;
    i64 bump();
    void record(const FrameMap& snapshot);
    FrameMap rewind(std::size_t steps);
    std::vector<std::string> history_rows() const;

private:
    std::vector<FrameMap> snapshots_;
    i64 revision_ = 0;
    i64 replayed_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    std::string register_frame(const Frame& frame);
    std::string update(const std::string& id,
                       const std::vector<std::pair<std::string, std::string>>& changes);
    std::string remove(const std::string& id);
    std::string rollback(std::size_t steps);
    std::string policy_band(const Frame& frame) const;

private:
    Registry& registry_;
    Journal& journal_;
};

std::string filter_frames(const std::vector<Frame>& frames, const FilterClauses& clauses);
std::string leaderboard(const std::vector<Frame>& frames, int limit);
std::string summarize(const std::vector<Frame>& frames);
std::string detail(const Frame& frame, i64 revision);
i64 median_score(const std::vector<i64>& sorted_scores);
i64 percentile90(const std::vector<i64>& sorted_scores);

}  // namespace engine

#endif
