#ifndef PANORAMA_APP_HPP
#define PANORAMA_APP_HPP

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

const int CAPACITY = 256;
const int COORD_LIMIT = 1000000;
const int LUM_LIMIT = 10000;
const int MODULUS = 1000003;

struct Frame {
    std::string fid;
    int x;
    int y;
    int w;
    int h;
    int lum;
    long long area() const;
};

struct Region {
    int x0;
    int y0;
    int x1;
    int y1;
};

struct AlignResult {
    int shifted;
    int total_shift;
    int seams;
    int span;
};

struct Stats {
    int count;
    long long area;
    int mean;
    int median;
    int minimum;
    int maximum;
    int span;
    long long checksum;
};

class Store {
public:
    Store();
    Frame *find(const std::string &fid);
    bool is_full() const;
    bool insert(const Frame &frame);
    Frame *erase(const std::string &fid);
    int count() const;
    int span_width() const;
    std::vector<Frame> &all();

private:
    std::vector<Frame> frames;
};

class History {
public:
    History();
    void begin();
    void record_add(const std::string &fid);
    void record_move(const std::string &fid, int old_x, int old_y);
    void record_lum(const std::string &fid, int old_lum);
    int depth() const;
    int undo(Store &store);

private:
    struct Entry {
        int kind;
        std::string fid;
        int old_x;
        int old_y;
        int old_lum;
    };
    std::vector<Entry> entries;
    std::vector<int> marks;
    int mark_limit;
};

std::vector<std::string> split_tokens(const std::string &line);
bool count_args(const std::vector<std::string> &tokens, std::size_t expected);
bool parse_integer(const std::string &token, int &value);
bool parse_bounded(const std::string &token, int low, int high, int &value);
bool valid_id(const std::string &token);

std::string apply_add(Store &store, History &history,
                      const std::vector<std::string> &tokens);
std::string apply_move(Store &store, History &history,
                       const std::vector<std::string> &tokens);
std::string apply_expose(Store &store, History &history,
                         const std::vector<std::string> &tokens);
AlignResult align_frames(Store &store, History &history, int tolerance);

bool parse_region(const std::vector<std::string> &tokens, Region &region,
                  std::string &error);
bool intersects(const Frame &frame, const Region &region);
std::vector<std::string> range_scan(Store &store, const Region &region);

std::vector<Frame *> order_for_align(Store &store);
std::vector<Frame *> rank_frames(Store &store, int limit);
std::vector<std::string> rank_ids(Store &store, int limit);
long long area_of(const Frame &frame);

std::string ids_line(const std::string &prefix,
                     const std::vector<std::string> &ids);
std::string stats_line(const Stats &stats);
Stats compute_stats(Store &store);
long long checksum_of(Store &store);

#endif
