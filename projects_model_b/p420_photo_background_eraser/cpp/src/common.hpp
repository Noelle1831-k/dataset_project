#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <functional>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

class Failure : public std::exception {
public:
    Status status;
    std::string code;
    Failure(Status s, std::string c) : status(s), code(std::move(c)) {}
    const char *what() const noexcept override { return code.c_str(); }
};

constexpr int MAX_SIDE = 1000;
constexpr int MAX_AREA = 1000000;
constexpr int REPLACE_MIN_BP = 2500;
constexpr const char *UNTOUCHED = "untouched";
constexpr const char *EDITING = "editing";
constexpr const char *READY = "ready";

struct Entry {
    std::string kind;
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int bg = 0;
    int area() const { return w * h; }
};

struct Image {
    std::string id;
    int width = 0;
    int height = 0;
    int area = 0;
    int base_bg = 0;
    int bg = 0;
    std::vector<uint8_t> mask;
    std::vector<Entry> journal;
};

Image make_image(const std::string &id, int width, int height, int bg);
int erased_count(const Image &image);
int coverage_bp(const Image &image);
std::string state_of(const Image &image);
bool valid_rect(const Image &image, int x, int y, int w, int h);

class Registry {
public:
    bool add(Image image);
    Image *find(const std::string &id);
    std::vector<Image *> all();
    std::size_t count() const;

private:
    std::unordered_map<std::string, Image> images_;
    std::vector<std::string> order_;
};

namespace journal {
void record(Image &image, const Entry &entry);
std::pair<int, int> rewind(Image &image, int steps,
                           const std::function<void(Image &, const Entry &)> &repaint);
int geometric_count(const Image &image);
std::string last_kind(const Image &image);
}

namespace lexer {
struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> args;
};
ParsedLine parse_line(const std::string &line);
std::vector<std::string> require_args(const std::map<std::string, std::string> &args,
                                      std::initializer_list<const char *> keys);
std::string decode_id(const std::string &raw);
i64 decode_int(const std::string &raw, i64 low = 0,
               i64 high = std::numeric_limits<i64>::max());
int decode_color(const std::string &raw);
std::string color_text(int value);
}

namespace ops {
struct RectOutcome {
    Image *image;
    int changed;
};
struct RollbackOutcome {
    Image *image;
    int old_revision;
    int new_revision;
};
Image &lookup(Registry &registry, const std::string &id);
Image &create(Registry &registry, const std::string &id, int width, int height, int bg);
RectOutcome erase(Registry &registry, const std::string &id, int x, int y, int w, int h);
RectOutcome restore(Registry &registry, const std::string &id, int x, int y, int w, int h);
Image &replace(Registry &registry, const std::string &id, int bg);
RollbackOutcome rollback(Registry &registry, const std::string &id, int steps);
}

namespace search {
struct Board {
    std::size_t matched = 0;
    std::vector<Image *> rows;
};
Board leaderboard(Registry &registry, const std::string &state,
                  const std::string &metric, int top);
}

namespace metrics {
struct AreaStats {
    int count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
};
AreaStats area_stats(const Image &image);
std::string create_line(const Image &image);
std::string erase_line(const Image &image, int added);
std::string restore_line(const Image &image, int removed);
std::string replace_line(const Image &image);
std::string rollback_line(const Image &image, int steps, int old_revision);
std::string inspect_line(const Image &image);
std::string leaderboard_header(std::size_t matched, std::size_t shown);
std::string leaderboard_row(int rank, const Image &image);
}
}
