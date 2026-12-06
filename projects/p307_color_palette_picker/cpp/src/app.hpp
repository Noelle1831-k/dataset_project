#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Color {
    int r;
    int g;
    int b;
};

struct PaletteEntry {
    int r;
    int g;
    int b;
    int count;
};

struct Photo {
    std::string pid;
    std::vector<Color> colors;
    std::vector<PaletteEntry> palette;
    bool has_palette;
};

struct Snapshot {
    std::map<std::string, Photo> photos;
    std::vector<std::string> order;
};

struct Store {
    std::map<std::string, Photo> photos;
    std::vector<std::string> order;

    bool has(const std::string &pid) const;
    Photo *get(const std::string &pid);
    void insert(const Photo &photo);
    bool remove(const std::string &pid);
    int photo_count() const;
    std::vector<const Photo *> all_photos() const;
    int palette_count() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct History {
    std::vector<Snapshot> frames;
    int limit;

    History();
    void record(const Store &store);
    bool rollback(Store &store);
    int depth() const;
    void clear();
};

std::vector<std::string> tokenize(const std::string &line);
bool is_identifier(const std::string &token);
bool parse_int(const std::string &token, int low, int high, int &value);
bool parse_hex(const std::string &token, Color &color);
std::string format_hex(const Color &color);
int trunc_div(int num, int den);

int bucket_key(const Color &color);
std::vector<PaletteEntry> build_palette(const std::vector<Color> &colors, int limit);

std::vector<std::string> add_photo(Store &store, History &history, const std::string &pid,
                                   const std::vector<Color> &colors);
std::vector<std::string> drop_photo(Store &store, History &history, const std::string &pid);
std::vector<std::string> extract_palette(Store &store, History &history, const std::string &pid, int limit);
std::vector<std::string> render_palette(const Photo &photo);

std::vector<std::string> palette_query(Store &store, const std::string &pid);
int distance_sq(const Color &a, const Color &b);
std::vector<std::string> match_query(Store &store, const std::string &pid, const Color &target);

bool is_scheme(const std::string &scheme);
int luminance(const Color &color);
void rgb_to_hsv(const Color &color, int &hue, int &sat, int &val);
Color hsv_to_rgb(int hue, int sat, int val);
std::vector<Color> harmony_colors(const std::string &scheme, const Color &base);
int median_of(std::vector<int> values);
std::string stats_line(const Store &store);
std::vector<std::string> harmony_lines(const std::string &scheme, const std::vector<Color> &colors);

int run_cli();

#endif
