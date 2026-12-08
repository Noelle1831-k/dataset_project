#ifndef VIDEOCLIPPER_COMMON_HPP
#define VIDEOCLIPPER_COMMON_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 kMaxPositionMs = 86400000;
constexpr i64 kMaxClipMs = 3600000;
constexpr int kMaxPriority = 9;
constexpr i64 kMaxScoreBp = 10000;
constexpr i64 kLongClipMs = 300000;
constexpr std::size_t kWordMax = 16;
constexpr i64 kFilterLimitMax = 100;

enum class Status { Ok, BadArg, Range, NotFound, Empty };

std::string status_code(Status status);

struct Clip {
    std::string id;
    std::string source;
    i64 start_ms;
    i64 end_ms;
    int priority;
    i64 score_bp;

    i64 length_ms() const;
    bool is_long() const;
};

using ClipMap = std::unordered_map<std::string, Clip>;

Status validate_fields(i64 start_ms, i64 end_ms, int priority, i64 score_bp);
Status make_clip(const std::string &id, const std::string &source,
                 i64 start_ms, i64 end_ms, int priority, i64 score_bp,
                 Clip &out);

namespace lex {

std::vector<std::string> split_tokens(const std::string &line);
bool decode_i64(const std::string &token, i64 &out);
bool decode_word(const std::string &token, std::string &out);
bool is_sort_key(const std::string &token);
bool is_order(const std::string &token);
bool decode_limit(const std::string &token, std::size_t &out);

}  // namespace lex

struct Registry {
    ClipMap items;

    std::size_t size() const;
    bool has(const std::string &id) const;
    const Clip *get(const std::string &id) const;
    void put(const Clip &clip);
    bool remove(const std::string &id);
    std::vector<Clip> all_clips() const;
    ClipMap snapshot() const;
    std::size_t restore(const ClipMap &saved);
};

class JournalLog {
public:
    JournalLog();
    std::size_t revision() const;
    bool can_restore(std::size_t target) const;
    std::size_t commit(ClipMap snapshot);
    bool rollback(i64 target, ClipMap &selected);
    std::size_t depth() const;

private:
    std::vector<ClipMap> history_;
};

class OperationEngine {
public:
    std::size_t revision() const;
    std::vector<std::string> register_clip(
        const std::string &id, const std::string &source, i64 start_ms,
        i64 end_ms, int priority, i64 score_bp);
    std::vector<std::string> update_clip(
        const std::string &id, i64 start_ms, i64 end_ms,
        int priority, i64 score_bp);
    std::vector<std::string> remove_clip(const std::string &id);
    std::vector<std::string> rollback(i64 target);

    Registry registry;

private:
    std::size_t commit_clip(const Clip &clip);
    JournalLog journal_;
};

struct FilterQuery {
    std::string source;
    i64 min_len;
    i64 max_len;
    std::string sort_key;
    bool descending;
    std::size_t limit;
};

struct FilterResult {
    std::size_t total;
    std::vector<Clip> rows;
};

FilterResult select_clips(const Registry &registry, const FilterQuery &query);

struct ReportSummary {
    i64 count;
    i64 total_len;
    i64 mean_len;
    i64 median_len;
    i64 p90_len;
    i64 min_len;
    i64 max_len;
    i64 avg_score;
    i64 long_clips;
};

ReportSummary summarize(const std::vector<Clip> &clips);
std::vector<std::string> render_report(const std::vector<Clip> &clips);
std::string render_clip(const Clip &clip);
std::vector<std::string> render_filter(std::size_t total,
                                       const std::vector<Clip> &rows);
std::vector<std::string> render_inspect(const Clip &clip,
                                        std::size_t revision);

}  // namespace engine

#endif
