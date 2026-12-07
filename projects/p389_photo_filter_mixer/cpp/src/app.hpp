#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Image {
    std::string id;
    int w;
    int h;
    int n;
    int rev;
    std::vector<int> px;
    std::vector<std::vector<int> > history;
};

struct Filter {
    std::string id;
    std::string op;
    int a;
    int b;
    int c;
    std::string r1;
    std::string r2;
};

struct Store {
    std::vector<Image> images;
    std::vector<Filter> filters;
    Image *find_image(const std::string &iid);
    Filter *find_filter(const std::string &fid);
    void add_image(const Image &img);
    void add_filter(const Filter &filt);
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, int lo, int hi, int &out);
bool parse_ident(const std::string &tok, std::string &out);
bool parse_ints(const std::vector<std::string> &toks, int lo, int hi, std::vector<int> &out);

std::vector<int> make_pixels(int n, int seed);

std::vector<std::string> cmd_def(Store &st, const std::vector<std::string> &args);
std::vector<std::string> cmd_load(Store &st, const std::vector<std::string> &args);
std::vector<std::string> cmd_apply(Store &st, const std::vector<std::string> &args);
std::vector<std::string> cmd_mix(Store &st, const std::vector<std::string> &args);

bool can_push(const Image &img);
bool push_snapshot(Image &img);
bool undo_image(Image &img);
size_t history_depth(const Image &img);
std::string history_summary(const Image &img);

std::vector<std::string> cmd_list(Store &st);
int total_pixels(Store &st);

int idiv(int num, int den);
int clamp8(int v);
int luma(int r, int g, int b);
void eval_filter(Store &st, const Filter &filt, int r, int g, int b,
                 int &out_r, int &out_g, int &out_b);
std::vector<int> apply_buffer(Store &st, const std::vector<int> &px, const Filter &filt, int bp);
std::vector<int> mix_buffer(Store &st, const std::vector<int> &px,
                            const Filter &left, const Filter &right, int t);
std::string format_stats(const Image &img);
int top_k(const Image &img, int k, std::vector<int> &idxs, std::vector<int> &lums);
std::vector<std::string> render_top(const Image &img, int k);

std::vector<std::string> dispatch(Store &st, const std::vector<std::string> &toks);
std::vector<std::string> run(const std::vector<std::string> &lines);
