#ifndef P276_APP_HPP
#define P276_APP_HPP

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

const int MAX_IMAGES = 32;
const int MAX_DIM = 64;
const int MAX_PIXELS = 4096;
const int MAX_HISTORY = 1000;

struct Image {
    std::string ident;
    int w;
    int h;
    int seed;
    std::vector<int> pixels;
    std::vector<std::vector<int>> history;
    Image(const std::string &name, int width, int height, int value_seed);
    int index(int x, int y) const;
};

struct Store {
    std::map<std::string, Image> images;
    Image *get(const std::string &ident);
    std::string create(const std::string &ident, int w, int h, int seed);
    std::vector<std::string> ids() const;
};

struct ParsedLine {
    std::string command;
    std::vector<std::string> args;
};

struct RankRow {
    std::string ident;
    int focus;
    long long total;
};

struct ImageStats {
    int count;
    int smallest;
    int largest;
    long long total;
    int mean;
    int focus;
};

bool parse_line(const std::string &line, ParsedLine &out);
bool parse_int(const std::string &token, long long &value);
bool parse_ints(const std::vector<std::string> &args, int count, std::vector<long long> &values);
bool valid_id(const std::string &token);

std::string load_image(Store &store, const std::string &ident, int w, int h, int seed);
std::string set_pixel(Store &store, const std::string &ident, int x, int y, int value);
std::string enhance_image(Store &store, const std::string &ident, int radius, int strength);
std::string undo_last(Store &store, const std::string &ident);
std::string scan_range(Store &store, const std::string &ident, int low, int high);
std::string rank_images(Store &store, int limit);
std::string stats_command(Store &store, const std::string &ident);

bool push_snapshot(Image &image);
bool pop_snapshot(Image &image, std::vector<int> &snapshot);
int history_size(const Image &image);
int focus_score(const Image &image);
std::vector<long long> build_integral(const std::vector<int> &pixels, int w, int h);
long long square_sum(const std::vector<long long> &prefix, int stride, int x0, int y0, int x1, int y1);
std::vector<RankRow> rank_rows(Store &store, int limit);
ImageStats image_statistics(const Image &image);

std::string handle_command(const ParsedLine &line, Store &store);

#endif
