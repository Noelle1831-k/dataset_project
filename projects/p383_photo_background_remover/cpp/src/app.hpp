#pragma once

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

const int MAX_DIM = 64;
const int MAX_IMAGES = 32;

class Err {
public:
    std::string code;
    std::string detail;
    Err(const std::string &code_text);
    Err(const std::string &code_text, const std::string &detail_text);
    std::string render() const;
};

struct Image {
    std::string image_id;
    int width;
    int height;
    std::vector<int> pixels;
    std::vector<int> mask;
    int replace_color;
    int bg_tone;
    Image();
    Image(const std::string &id, int w, int h, int seed);
    Image clone() const;
    int index(int x, int y) const;
    int subject_count() const;
    int background_count() const;
};

struct Box {
    bool found;
    int x1;
    int y1;
    int x2;
    int y2;
};

struct Store {
    std::vector<std::string> order;
    std::vector<Image> images;
    int find_index(const std::string &image_id) const;
    Image &lookup(const std::string &image_id);
    Image create(const std::string &image_id, int width, int height, int seed);
    void restore(const Image &image);
    void discard(const std::string &image_id);
    int count() const;
};

struct Entry {
    std::string op;
    std::string image_id;
    bool has_snapshot;
    Image snapshot;
    Entry(const std::string &op_text, const std::string &id, bool present, const Image &state);
};

struct History {
    std::vector<Entry> entries;
    int limit;
    History();
    void push_absent(const std::string &op, const std::string &image_id);
    void push_snapshot(const std::string &op, const std::string &image_id, const Image &state);
    int depth() const;
    std::string undo(Store &store);
};

struct RankRow {
    int ratio;
    std::string image_id;
    int subj;
};

std::vector<std::string> tokenize(const std::string &line);
int parse_int(const std::string &tok);
int in_range(int value, int low, int high);
bool valid_id(const std::string &text);
std::string need_id(const std::string &text);
void need_argc(const std::vector<std::string> &args, int count);

int corners_tone(const Image &image);
Box bbox_of(const Image &image);

std::vector<std::string> cmd_def(Store &store, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmd_bg(Store &store, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmd_select(Store &store, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmd_replace(Store &store, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmd_crop(Store &store, History &history, const std::vector<std::string> &args);

int coverage_bps(int subject, int pixels);
int subject_mean(const Image &image);
std::string bbox_text(const Image &image);
std::vector<std::string> cmd_query(Store &store, History &history, const std::vector<std::string> &args);

std::vector<RankRow> rank_entries(const Store &store);
std::vector<std::string> cmd_top(Store &store, History &history, const std::vector<std::string> &args);
int best_subject_mean(const Store &store);

int global_mean(const Store &store);
void totals(const Store &store, int &pixels, int &subject, int &background);
std::vector<std::string> cmd_stats(Store &store, History &history, const std::vector<std::string> &args);

std::vector<std::string> dispatch(Store &store, History &history, const std::vector<std::string> &tokens);
int run(const std::vector<std::string> &lines);
