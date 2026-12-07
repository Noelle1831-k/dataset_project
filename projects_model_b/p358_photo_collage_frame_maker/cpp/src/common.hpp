#pragma once
#include <algorithm>
#include <cctype>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
const i64 CANVAS = 12000;
const int MAX_ITEMS = 128;

enum class Frame { None, Oak, Gold, Film, Linen };
enum class Status { Ok, BadArg, NotFound, Empty };

struct Photo {
    std::string id;
    i64 native_w = 0;
    i64 native_h = 0;
    Frame frame = Frame::None;
    i64 x = 0;
    i64 y = 0;
    i64 scale_bp = 10000;
    i64 layer = 0;
    i64 rotation = 0;
    bool placed = false;
};

struct Dims { i64 width; i64 height; i64 area; };

struct Registry {
    std::map<std::string, Photo> items;
    Photo *find(const std::string &id);
    const Photo *find(const std::string &id) const;
    bool add(const Photo &photo);
    bool remove(const std::string &id);
    std::size_t count() const;
    std::size_t placed_count() const;
    std::vector<Photo> ordered() const;
    Registry clone() const;
};

struct Journal {
    std::deque<Registry> states;
    void commit(const Registry &registry);
    i64 depth() const;
    bool rollback(Registry &registry, i64 steps, i64 &remaining);
};

std::vector<std::string> lex_split(const std::string &line);
bool lex_valid_id(const std::string &value);
bool lex_parse_int(const std::string &token, i64 low, i64 high, i64 &value);
bool lex_field(const std::string &token, std::string &key, std::string &value);
bool lex_frame(const std::string &token, Frame &frame);
const char *frame_name(Frame frame);
i64 frame_border(Frame frame);
Dims outer_dims(const Photo &photo);
i64 visible_area(const Photo &photo);

class OperationEngine {
    Registry &registry_;
    bool mutated_ = false;
    bool fail(std::vector<std::string> &out, const std::string &code);
    bool done(std::vector<std::string> &out, const std::vector<std::string> &lines);
public:
    explicit OperationEngine(Registry &registry) : registry_(registry) {}
    bool mutated() const { return mutated_; }
    void reset() { mutated_ = false; }
    bool register_photo(const std::vector<std::string> &args, std::vector<std::string> &out);
    bool place(const std::vector<std::string> &args, std::vector<std::string> &out);
    bool update(const std::vector<std::string> &args, std::vector<std::string> &out);
    bool remove_photo(const std::vector<std::string> &args, std::vector<std::string> &out);
};

bool run_filter(Registry &registry, const std::vector<std::string> &args, std::vector<std::string> &out);
std::vector<std::string> build_report(Registry &registry);
} // namespace engine
