#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Sample {
    std::string ident;
    std::string label;
    i64 x = 0;
    i64 y = 0;
};

struct Centroid {
    i64 x = 0;
    i64 y = 0;
};

using Model = std::map<std::string, Centroid>;

struct Snapshot {
    std::map<std::string, Sample> samples;
    Model model;
    bool trained = false;
};

struct ClassRow {
    std::string label;
    int count = 0;
    i64 cx = 0;
    i64 cy = 0;
    i64 spread = 0;
};

struct Result {
    bool ok = false;
    std::string error;
    std::string kind;
    std::string id;
    std::string label;
    int total = 0;
    int classes = 0;
    int samples = 0;
    int accuracy_bps = 0;
    i64 distance = 0;
    int centroids = 0;
    int restored = 0;
    bool trained = false;
    std::vector<ClassRow> rows;
};

struct Decoded {
    i64 value = 0;
    std::string error;
};

std::vector<std::string> tokenize(const std::string &line);
bool is_identifier(const std::string &text);
bool is_label(const std::string &text);
Decoded decode_int(const std::string &token, i64 low, i64 high);
Decoded decode_coord(const std::string &token);

Sample make_sample(const std::string &ident, const std::string &label, i64 x, i64 y);
i64 trunc_div(i64 total, i64 count);
Centroid centroid_of(const std::vector<Sample> &samples);
i64 squared_distance(i64 x1, i64 y1, i64 x2, i64 y2);

class Registry {
public:
    bool add(const Sample &sample);
    bool update(const Sample &sample);
    bool remove(const std::string &ident);
    const Sample *get(const std::string &ident) const;
    int count() const;
    std::vector<Sample> all_samples() const;
    std::map<std::string, Sample> snapshot() const;
    void restore(const std::map<std::string, Sample> &saved);

private:
    std::map<std::string, Sample> items_;
};

class Journal {
public:
    void record(const Snapshot &snapshot);
    int depth() const;
    int restore(int steps, Snapshot &out);
    void clear();

private:
    std::deque<Snapshot> snapshots_;
};

std::pair<std::string, i64> nearest_centroid(const Model &model, i64 x, i64 y);
Model rebuild_model(const std::vector<Sample> &samples);
std::vector<ClassRow> rank_classes(const std::vector<Sample> &samples,
                                   const Model &model, int limit, int min_count);

i64 accuracy_bps(const std::vector<Sample> &samples, const Model &model);
std::vector<std::string> format_result(const Result &result);

class Engine {
public:
    Result register_sample(const Sample &sample);
    Result update_sample(const Sample &sample);
    Result remove_sample(const std::string &ident);
    Result train();
    Result predict(i64 x, i64 y);
    Result leaderboard(int limit, int min_count);
    Result rollback(int steps);

private:
    Snapshot capture() const;
    void checkpoint();

    Registry registry_;
    Journal journal_;
    Model model_;
    bool has_model_ = false;
};

}  // namespace engine
