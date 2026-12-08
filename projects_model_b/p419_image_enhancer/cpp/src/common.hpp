#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int MIN_DIM = 1;
constexpr int MAX_DIM = 64;
constexpr int MAX_DEPTH = 64;

enum class Status { Ok, BadArg, NotFound, Exists, Empty, History };

struct Image {
    std::string id;
    int w = 0;
    int h = 0;
    std::vector<unsigned char> px;
};

struct Registry {
    std::unordered_map<std::string, Image> items;
    size_t count() const;
    bool has(const std::string& id) const;
    Image* find(const std::string& id);
    const Image* find(const std::string& id) const;
    bool add(const Image& image);
    void put(const Image& image);
    std::vector<Image> all() const;
};

struct Journal {
    std::unordered_map<std::string, std::deque<Image>> stacks;
    size_t depth(const std::string& id) const;
    void record(const Image& image);
    bool take(const std::string& id, int steps, Image& snapshot);
    void discard(const std::string& id);
};

int clamp_int(i64 value, int low = 0, int high = 255);
i64 trunc_div(i64 a, i64 b);
std::vector<unsigned char> generate_pixels(int width, int height, int seed);
Image build_image(const std::string& id, int width, int height, int seed);
i64 pixel_checksum(const Image& image);

Image adjust_pixels(const Image& image, int brightness, int contrast);
Image filter_pixels(const Image& image, const std::string& name);
Image crop_image(const Image& image, int x, int y, int width, int height);
Image resize_image(const Image& image, int width, int height);
Image apply_mode(const Image& image, const std::string& mode,
                 const std::vector<std::string>& args);

struct Stats {
    i64 n = 0;
    int min_value = 0;
    int max_value = 0;
    i64 mean = 0;
    int median = 0;
    int p90 = 0;
    i64 checksum = 0;
};

Stats compute_stats(const Image& image);
std::vector<int> histogram(const Image& image);
i64 metric_value(const Image& image, const std::string& name);
std::string format_inspect(const Image& image);
std::vector<Image> rank_images(const std::vector<Image>& images,
                               const std::string& metric, const std::string& order,
                               int top, int min_width, int max_width);
std::vector<std::string> format_rows(const std::vector<Image>& images,
                                     const std::string& metric);

std::vector<std::string> split_tokens(const std::string& line);
bool parse_int(const std::string& text, int low, int high, int& value);
bool valid_id(const std::string& text);
std::string lower_word(const std::string& text);

}  // namespace engine
