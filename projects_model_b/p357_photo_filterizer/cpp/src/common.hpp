#ifndef PHOTO_FILTERIZER_COMMON_HPP
#define PHOTO_FILTERIZER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 kMinPixels = 1;
constexpr i64 kMaxPixels = 1000000;
constexpr i64 kHighIntensity = 90;

struct EngineError {
    std::string code;
    explicit EngineError(std::string value) : code(std::move(value)) {}
};

struct SnapshotView {
    std::string filter_name;
    i64 intensity = 0;
    i64 revisions = 0;
};

struct Photo {
    std::string photo_id;
    i64 pixels = 0;
    std::string filter_name = "none";
    i64 intensity = 0;
    i64 revisions = 0;

    Photo() = default;
    Photo(std::string id, i64 pixel_count);
    i64 score() const;
    SnapshotView snapshot() const;
};

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> fields;
};

bool is_blank(const std::string &line);
i64 decode_int(const std::string &text, i64 low, i64 high, const std::string &code);
std::string decode_id(const std::string &text);
std::string decode_word(const std::string &text);
ParsedLine parse_line(const std::string &line);

std::string decode_filter(const std::string &name);
bool validate_apply(const Photo &photo, const std::string &filter_name, i64 intensity);
bool validate_update(const Photo &photo, i64 intensity);
bool apply_edit(Photo &photo, const std::string &filter_name, i64 intensity);
void restore_photo(Photo &photo, const SnapshotView &snapshot);

class Registry {
public:
    bool add(const Photo &photo);
    Photo *find(const std::string &photo_id);
    Photo &require(const std::string &photo_id);
    std::vector<Photo> all() const;
    std::vector<std::string> ordered_ids() const;
    std::map<std::string, i64> filter_counts() const;
    i64 total_pixels() const;
    i64 size() const;
    void mark_edit();
    void mark_rollback();
    i64 edit_count() const;
    i64 rollback_count() const;
private:
    std::unordered_map<std::string, Photo> photos;
    std::vector<std::string> order;
    i64 edits = 0;
    i64 rollbacks = 0;
};

class Journal {
public:
    void push(const std::string &photo_id, const SnapshotView &snapshot);
    bool pop(const std::string &photo_id, SnapshotView &out);
    i64 depth(const std::string &photo_id) const;
    i64 total_depth() const;
    bool has_history(const std::string &photo_id) const;
    void discard(const std::string &photo_id);
    i64 push_total() const;
    i64 pop_total() const;
private:
    std::unordered_map<std::string, std::deque<SnapshotView>> histories;
    i64 pushes = 0;
    i64 pops = 0;
};

void require_keys(const std::map<std::string, std::string> &fields,
                  const std::vector<std::string> &required,
                  const std::vector<std::string> &optional = {});

class OperationEngine {
public:
    explicit OperationEngine(Registry &registry, Journal &journal);
    std::string load(const std::map<std::string, std::string> &fields);
    std::string apply(const std::map<std::string, std::string> &fields);
    std::string update(const std::map<std::string, std::string> &fields);
    std::string rollback(const std::map<std::string, std::string> &fields);
    std::string inspect(const std::map<std::string, std::string> &fields);
private:
    Registry &registry_;
    Journal &journal_;
};

bool passes(const Photo &photo, const std::string &filter_name, i64 minimum, i64 maximum);
std::vector<Photo> select_photos(const std::vector<Photo> &photos, const std::string &filter_name,
                                 i64 minimum, i64 maximum);
std::vector<Photo> order_photos(std::vector<Photo> photos, const std::string &order);
std::vector<Photo> leaderboard(std::vector<Photo> photos, i64 top);
std::vector<Photo> truncate(std::vector<Photo> photos, i64 top);

i64 mean_bp(const std::vector<i64> &values);
i64 percentile(std::vector<i64> values, i64 rank);
i64 median(std::vector<i64> values);
std::string top_filter(const std::map<std::string, i64> &counts);
std::string format_photo(const Photo &photo);
std::vector<std::string> format_results(const std::vector<Photo> &photos);
std::vector<std::string> format_ranking(const std::vector<Photo> &photos);
std::string render_report(const Registry &registry, const Journal &journal);

}  // namespace engine

#endif
