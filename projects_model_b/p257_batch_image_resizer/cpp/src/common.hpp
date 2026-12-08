#pragma once
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
inline constexpr i64 MAX_DIM = 20000;
inline const std::vector<std::string> FORMATS{"JPEG", "PNG", "GIF"};
inline const std::vector<std::string> MODES{"FIT", "CROP", "STRETCH"};

enum class Status { Ok, BadArg, NotFound, Empty };
inline const std::string ERR_SYNTAX = "ERR BAD_SYNTAX";
inline const std::string ERR_ARG = "ERR BAD_ARG";
inline const std::string ERR_DUP = "ERR DUP_ID";
inline const std::string ERR_MISSING = "ERR NOT_FOUND";
inline const std::string ERR_RANGE = "ERR RANGE";

struct ImageRecord {
    std::string ident;
    i64 width = 0;
    i64 height = 0;
    std::string fmt;
    std::string mode;
    i64 out_w = 0;
    i64 out_h = 0;
    bool resized = false;
    std::pair<i64, i64> effectiveSize() const;
    i64 area() const;
};

std::vector<std::string> tokenize(const std::string &line);
bool decodeInt(const std::string &text, i64 low, i64 high, i64 &value);
bool validId(const std::string &text);
std::string decodeEnum(const std::string &text, const std::vector<std::string> &choices);
ImageRecord buildRecord(const std::string &ident, i64 width, i64 height,
                        const std::string &fmt, const std::string &mode);
std::pair<i64, i64> computeResize(const ImageRecord &record, i64 target_w, i64 target_h);

class Registry {
public:
    ImageRecord *find(const std::string &ident);
    const ImageRecord *find(const std::string &ident) const;
    bool add(const ImageRecord &record);
    bool remove(const std::string &ident);
    std::vector<ImageRecord> values() const;
    i64 count() const;
    i64 resizedCount() const;
    std::vector<ImageRecord> snapshot() const;
    void restore(const std::vector<ImageRecord> &state);
private:
    std::unordered_map<std::string, ImageRecord> items_;
    i64 mutations_ = 0;
};

class Journal {
public:
    void record(const std::string &label, const Registry &registry);
    bool rewind(Registry &registry, std::size_t steps);
    std::size_t size() const;
private:
    std::vector<std::vector<ImageRecord>> frames_;
    std::vector<std::string> labels_;
    std::size_t limit_ = 512;
};

std::vector<ImageRecord> filterRecords(const std::vector<ImageRecord> &records,
                                       const std::string &fmt, i64 min_w, i64 min_h);
std::vector<ImageRecord> leaderboard(const std::vector<ImageRecord> &records, i64 limit);

struct Metrics {
    i64 count = 0;
    i64 resized = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
};

Metrics calculateMetrics(const std::vector<ImageRecord> &records, i64 resized);
std::string renderReport(const std::vector<ImageRecord> &records, i64 resized);

class Engine {
public:
    Engine() = default;
    std::string execute(const std::vector<std::string> &tokens);
private:
    std::string handleRegister(const std::vector<std::string> &tokens);
    std::string handleResize(const std::vector<std::string> &tokens);
    std::string handleRemove(const std::vector<std::string> &tokens);
    std::string handleRollback(const std::vector<std::string> &tokens);
    std::string handleFilter(const std::vector<std::string> &tokens);
    std::string handleLeaderboard(const std::vector<std::string> &tokens);
    std::string handleReport(const std::vector<std::string> &tokens);
    Registry registry_;
    Journal journal_;
};
}
