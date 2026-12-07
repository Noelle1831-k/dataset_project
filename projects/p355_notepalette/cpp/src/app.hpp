#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

struct Color {
    std::string hex;
    int r;
    int g;
    int b;
    std::string note;
};

struct Palette {
    int id;
    std::string name;
    std::string cat;
    std::vector<Color> colors;
};

struct Store {
    std::vector<Palette> palettes;

    Palette *get(int pid);
    bool exists(int pid) const;
    Palette *create(int pid, const std::string &name, const std::string &cat);
    std::vector<int> ids() const;
    int count() const;
    int color_total() const;
    Store clone() const;
    void restore(const Store &snap);
};

struct Stats {
    int n;
    int avg;
    int minv;
    int maxv;
    int buckets;
    int contrast;
};

struct GlobalStats {
    int palettes;
    int colors;
    int avg;
    int buckets;
};

struct History {
    std::vector<Store> frames;

    int depth() const;
    void commit(const Store &snap);
    int revert(Store &store, int want);
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_uint(const std::string &tok, int lo, int hi, int &value);
bool parse_hex(const std::string &tok, int &r, int &g, int &b);
bool valid_name(const std::string &tok);
bool parse_note(const std::string &tok, std::string &out);
bool parse_category(const std::string &tok, std::string &out);
bool arity(int count, int low, int high);

bool make_color(const std::string &hex, const std::string &note, Color &out);

bool mut_dispatch(Store &store, const std::string &cmd,
                   const std::vector<std::string> &toks, std::string &line);
bool hist_handle(Store &store, History &history,
                 const std::vector<std::string> &toks, std::string &line);

std::vector<std::string> query_handle(Store &store, const std::vector<std::string> &toks);
std::vector<std::string> rank_handle(Store &store, const std::vector<std::string> &toks);
std::vector<std::string> stats_handle(Store &store, const std::vector<std::string> &toks);

int tdiv(int a, int b);
int lum_of(const Color &col);
int hue_of(const Color &col);
int bucket_of(const Color &col);
int popcount(int mask);
int hue_mask(const std::vector<Color> &colors);
Stats palette_stats(const std::vector<Color> &colors);
int score_of(const Stats &st);
GlobalStats aggregate_stats(Store &store);

#endif
