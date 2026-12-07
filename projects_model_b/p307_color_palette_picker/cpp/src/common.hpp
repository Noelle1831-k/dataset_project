#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int MAX_PROJECTS = 32;
constexpr int MAX_COLORS = 64;
constexpr int MAX_PALETTE = 8;
constexpr i64 MIN_WEIGHT = 1;
constexpr i64 MAX_WEIGHT = 1000;

enum class Status {
    Ok,
    BadArg,
    BadId,
    BadHex,
    BadWeight,
    BadBucket,
    NotFound,
    Exists,
    Capacity,
    Syntax,
    Unknown,
    Empty,
    Internal
};

struct Color {
    std::string hex;
    i64 weight = 0;
    i64 r = 0;
    i64 g = 0;
    i64 b = 0;
    i64 lum = 0;
    i64 bucket = 0;
    std::string complement;
};

struct ParseResult {
    bool ok = false;
    std::string command;
    std::vector<std::string> args;
    Status error = Status::Ok;
};

struct Summary {
    i64 count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 dominant = -1;
};

std::vector<std::string> lex_tokenize(const std::string &line);
bool lex_decode_project(const std::string &token, std::string &out);
bool lex_decode_hex(const std::string &token, std::string &out);
bool lex_decode_uint(const std::string &token, i64 low, i64 high, i64 &out);
bool lex_decode_bucket(const std::string &token, i64 &out);
ParseResult lex_parse(const std::string &line);
const char *status_code(Status status);

Color dom_build_color(const std::string &hex, i64 weight);
bool dom_weight_in_range(i64 weight);
std::string dom_color_label(const Color &color);
std::string dom_color_triplet(const Color &color);

class Registry {
  public:
    bool create(const std::string &project_id);
    bool has(const std::string &project_id) const;
    std::vector<Color> *colors(const std::string &project_id);
    const std::vector<Color> *colors(const std::string &project_id) const;
    Color *find(const std::string &project_id, const std::string &hex);
    bool add(const std::string &project_id, const Color &color);
    bool update(const std::string &project_id, const std::string &hex, i64 weight);
    bool remove(const std::string &project_id, const std::string &hex);
    std::vector<std::pair<std::string, i64>> snapshot(const std::string &project_id) const;
    int restore(const std::string &project_id,
                const std::vector<std::pair<std::string, i64>> &pairs);
    std::size_t project_count() const;
    bool at_capacity() const;
    std::size_t total_swatches() const;
    std::size_t add_calls() const { return add_calls_; }
    std::size_t remove_calls() const { return remove_calls_; }

  private:
    std::unordered_map<std::string, std::vector<Color>> projects_;
    std::size_t add_calls_ = 0;
    std::size_t remove_calls_ = 0;
};

class JournalLog {
  public:
    void ensure(const std::string &project_id);
    int push(const std::string &project_id,
             const std::vector<std::pair<std::string, i64>> &pairs);
    int depth(const std::string &project_id) const;
    bool rewind(const std::string &project_id, i64 steps,
                std::vector<std::pair<std::string, i64>> &target, int &remaining);
    void clear(const std::string &project_id);
    std::size_t pushes() const { return pushes_; }

  private:
    std::unordered_map<std::string,
                       std::vector<std::vector<std::pair<std::string, i64>>>>
        histories_;
    std::size_t pushes_ = 0;
};

std::vector<Color> srch_ordered(const std::vector<Color> &colors);
std::vector<Color> srch_filter(const std::vector<Color> &colors, i64 minimum,
                               i64 bucket);
std::vector<Color> srch_top(const std::vector<Color> &colors, i64 count);
std::vector<i64> srch_bucket_histogram(const std::vector<Color> &colors);

Summary met_rollup(const std::vector<Color> &colors);
std::string met_render_palette(const std::string &project_id,
                               const std::vector<Color> &colors);
std::string met_render_metrics(const Summary &summary);

class OperationEngine {
  public:
    std::vector<std::string> execute(const std::string &command,
                                     const std::vector<std::string> &args);
    const Registry &registry() const { return registry_; }
    const JournalLog &journal() const { return journal_; }

  private:
    std::vector<std::string> create_project(const std::vector<std::string> &args);
    std::vector<std::string> add_color(const std::vector<std::string> &args);
    std::vector<std::string> update_color(const std::vector<std::string> &args);
    std::vector<std::string> remove_color(const std::vector<std::string> &args);
    std::vector<std::string> filter_project(const std::vector<std::string> &args);
    std::vector<std::string> palette_project(const std::vector<std::string> &args);
    std::vector<std::string> rollback_project(const std::vector<std::string> &args);

    Registry registry_;
    JournalLog journal_;
};

}  // namespace engine
