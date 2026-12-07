#pragma once
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>

const int MAX_PALETTES = 16;
const int MAX_COLORS = 64;
const int MAX_HISTORY = 32;

struct Color {
    int r;
    int g;
    int b;
};

struct Palette {
    std::string id;
    std::string name;
    std::vector<Color> colors;
};

struct Snapshot {
    std::vector<Palette> palettes;
};

struct Store {
    std::vector<Palette> palettes;
    std::vector<Snapshot> history;
};

std::string clean_line(const std::string &line);
std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &text, long &value);
bool in_range(long value, long low, long high);
bool valid_id(const std::string &text);
bool valid_name(const std::string &text);
bool parse_hex(const std::string &text, int &r, int &g, int &b);
std::string format_hex(int r, int g, int b);

Palette *find_palette(Store &store, const std::string &id);
void create_palette(Store &store, const std::string &id, const std::string &name);
int append_color(Palette &palette, const Color &color);

Snapshot capture(const Store &store);
void history_record(Store &store);
bool history_restore(Store &store);

int luminance(const Color &color);
bool has_color(const std::vector<Color> &colors, int r, int g, int b);
std::vector<int> filter_range(const Palette &palette, int low, int high);
std::vector<int> ranked_indices(const Palette &palette, int low, int high);
std::string rank_text(const Palette &palette, int requested, int low, int high);

std::string palette_create(Store &store, const std::string &id, const std::string &name);
std::string swatch_add(Store &store, const std::string &id, const std::string &hex_text);
std::string swatch_adjust(Store &store, const std::string &id, const std::string &index_text, const std::string &sat_text, const std::string &bright_text, const std::string &contrast_text);
std::string swatch_mix(Store &store, const std::string &id, const std::string &left_text, const std::string &right_text, const std::string &percent_text);
std::string stats_text(const Palette &palette);
std::string dispatch(Store &store, const std::vector<std::string> &tokens);
