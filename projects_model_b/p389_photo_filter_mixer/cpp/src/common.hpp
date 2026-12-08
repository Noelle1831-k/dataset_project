#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 SCALE = 10000;
constexpr int MAX_LAYERS = 16;
constexpr int MAX_HISTORY = 4096;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Decoded {
    bool ok;
    i64 value;
    Status status;
};

struct Filter {
    std::string filter_id;
    std::string category;
    i64 strength_bp;
    i64 r_shift;
    i64 g_shift;
    i64 b_shift;
};

struct Layer {
    std::string filter_id;
    i64 mix_bp;
};

struct Image {
    std::string image_id;
    i64 width;
    i64 height;
    i64 r;
    i64 g;
    i64 b;
    i64 revision;
    std::vector<Layer> layers;
};

struct MixMetrics {
    i64 count;
    i64 mean;
    i64 median;
    i64 maximum;
    i64 spread;
};

std::optional<std::string> clean_line(const std::string &raw);
std::vector<std::string> tokenize(const std::string &text);
Decoded decode_int(const std::string &token);
Decoded decode_range(const std::string &token, i64 low, i64 high);
bool valid_id(const std::string &token);
bool valid_category(const std::string &token);

i64 clamp_channel(i64 value);
i64 scale_signed(i64 value, i64 basis_points);
std::array<i64, 3> layer_effect(const Filter &preset, i64 mix_bp);
std::array<i64, 3> compose_color(const Image &image,
                                 const std::unordered_map<std::string, Filter> &presets);
i64 luma_of(i64 red, i64 green, i64 blue);
Filter clone_filter(const Filter &source);
Image clone_image(const Image &source);

class Registry {
public:
    Filter *get_filter(const std::string &filter_id);
    const Filter *get_filter(const std::string &filter_id) const;
    Image *get_image(const std::string &image_id);
    const Image *get_image(const std::string &image_id) const;
    void put_filter(const Filter &preset);
    void put_image(const Image &image);
    bool drop_filter(const std::string &filter_id);
    bool drop_image(const std::string &image_id);
    std::vector<const Filter *> filter_ptrs() const;
    const std::unordered_map<std::string, Filter> &filters_map() const;
    i64 filter_count() const;
    i64 image_count() const;
    i64 usage(const std::string &filter_id) const;
    i64 total_layers() const;
    std::map<std::string, i64> category_counts() const;

private:
    std::unordered_map<std::string, Filter> filters_;
    std::unordered_map<std::string, Image> images_;
};

class Journal {
public:
    explicit Journal(Registry &registry);
    i64 size() const;
    bool record_filter(const std::string &filter_id);
    bool record_image(const std::string &image_id);
    bool undo_one();
    i64 rollback(i64 steps);

private:
    struct Snapshot {
        bool is_filter;
        std::string key;
        std::optional<Filter> filter;
        std::optional<Image> image;
    };

    Registry &registry_;
    std::deque<Snapshot> entries_;
};

MixMetrics summarize(const std::vector<i64> &values);
std::string render_mix_line(const std::vector<i64> &values);
std::string render_search_header(i64 count, const std::vector<i64> &values);
std::string format_delta(const Filter &preset);
std::string format_filter_line(const Filter &preset, i64 uses);

std::vector<std::string> search_presets(Registry &registry,
                                        const std::string &category,
                                        i64 minimum_bp);

class OperationEngine {
public:
    OperationEngine();
    std::vector<std::string> define(const std::vector<std::string> &tokens);
    std::vector<std::string> load(const std::vector<std::string> &tokens);
    std::vector<std::string> apply(const std::vector<std::string> &tokens);
    std::vector<std::string> adjust(const std::vector<std::string> &tokens);
    std::vector<std::string> inspect(const std::vector<std::string> &tokens);
    std::vector<std::string> search(const std::vector<std::string> &tokens);
    std::vector<std::string> rollback(const std::vector<std::string> &tokens);

private:
    Registry registry_;
    Journal journal_;
};

std::vector<std::string> dispatch(OperationEngine &engine,
                                 const std::vector<std::string> &tokens);

}  // namespace engine
