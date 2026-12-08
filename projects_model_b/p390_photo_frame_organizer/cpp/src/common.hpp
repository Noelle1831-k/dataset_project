#ifndef PHOTO_FRAME_COMMON_HPP
#define PHOTO_FRAME_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Pairs = std::map<std::string, std::string>;

enum class Status { Ok, Syntax, BadArg, NotFound, Conflict, Empty };

struct ParseError {
    Status status;
    explicit ParseError(Status code) : status(code) {}
};

struct Frame {
    std::string id;
    std::string name;
    std::string theme;
    i64 width = 0;
    i64 height = 0;
    i64 rating = 0;
    std::string status = "active";
    std::vector<std::string> tags;

    i64 area() const;
    std::string record() const;
};

struct FilterSpec {
    std::optional<std::string> theme;
    std::optional<std::string> status;
    std::optional<std::string> tag;
    std::optional<i64> min_width;
    std::optional<i64> max_width;
    std::optional<i64> min_height;
    std::optional<i64> max_height;
    std::optional<i64> min_rating;
    std::optional<i64> max_rating;
    std::optional<i64> min_area;
    std::optional<i64> max_area;
    std::string sort_key = "id";
    bool descending = false;
    i64 limit = 50;
};

struct RankRow {
    i64 position;
    Frame frame;
    i64 value;
};

struct Stats {
    i64 count = 0;
    i64 mean_rating = 0;
    i64 median_rating = 0;
    i64 p90_rating = 0;
    i64 min_area = 0;
    i64 max_area = 0;
    i64 mean_area = 0;
};

class Registry {
public:
    bool contains(const std::string &id) const;
    const Frame *get(const std::string &id) const;
    void put(const Frame &frame);
    void remove(const std::string &id);
    i64 count() const;
    std::vector<Frame> ordered() const;
    std::map<std::string, i64> aggregate() const;
    std::vector<Frame> snapshot() const;
    void restore(const std::vector<Frame> &frames);

private:
    std::map<std::string, Frame> frames_;
};

class JournalLog {
public:
    JournalLog();
    i64 version() const;
    i64 record(Registry &registry, const std::string &kind);
    i64 history_size() const;
    const std::vector<Frame> *read(i64 version) const;
    std::string operation(i64 version) const;
    std::optional<i64> rollback(Registry &registry, i64 target);

private:
    std::vector<std::vector<Frame>> snapshots_;
    std::vector<std::string> kinds_;
};

class OperationEngine {
public:
    std::vector<std::string> register_frame(const Pairs &pairs);
    std::vector<std::string> update_frame(const Pairs &pairs);
    std::vector<std::string> remove_frame(const Pairs &pairs);
    std::vector<std::string> inspect_frame(const Pairs &pairs);
    std::vector<std::string> filter_command(const Pairs &pairs);
    std::vector<std::string> leaderboard(const Pairs &pairs);
    std::vector<std::string> rollback(const Pairs &pairs);

private:
    Registry registry_;
    JournalLog journal_;
};

std::vector<std::string> tokenize(const std::string &line);
std::string read_command(const std::vector<std::string> &tokens);
Pairs read_pairs(const std::vector<std::string> &tokens);
i64 decode_int(const std::string &value, i64 low, i64 high);
std::string decode_token(const std::string &value, std::size_t maximum);
std::string lower_text(const std::string &value);
std::string error_text(Status status);

Frame build_frame(const Pairs &pairs);
Frame apply_update(const Frame &frame, const Pairs &pairs);
std::vector<std::string> make_tags(const std::string &raw);

FilterSpec parse_filter(const Pairs &pairs);
bool matches(const Frame &frame, const FilterSpec &criteria);
std::vector<Frame> filter_frames(const std::vector<Frame> &frames,
                                 const FilterSpec &criteria);
i64 decode_version(const std::string &value);
void parse_leaderboard(const Pairs &pairs, std::string &metric, i64 &top);
std::vector<RankRow> top_frames(const std::vector<Frame> &frames,
                               const std::string &metric, i64 top);

Stats evaluate_metrics(const std::vector<Frame> &frames);
std::string format_stats(const std::vector<Frame> &frames);

} // namespace engine

#endif
