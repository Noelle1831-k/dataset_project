#ifndef NUMBER_CONNECT_COMMON_HPP
#define NUMBER_CONNECT_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using i64 = long long;

namespace engine {

inline constexpr const char* ST_OK = "OK";
inline constexpr const char* ST_BAD_ARG = "ERR SYNTAX";
inline constexpr const char* ST_RANGE = "ERR RANGE";
inline constexpr const char* ST_NOT_FOUND = "ERR NOENT";
inline constexpr const char* ST_DUP = "ERR DUP";
inline constexpr const char* ST_FULL = "ERR FULL";
inline constexpr const char* ST_CHAIN = "ERR CHAIN";
inline constexpr const char* ST_USED = "ERR USED";
inline constexpr const char* ST_SELF = "ERR SELF";
inline constexpr const char* ST_EMPTY = "ERR EMPTY";
inline constexpr const char* ST_STATE = "ERR STATE";
inline constexpr i64 JOURNAL_DEPTH = 512;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class ArgKind { Cap, Id, Num, Pos, Undo, K, MinLen };

struct Tile {
    i64 tid = 0;
    i64 num = 0;
    i64 x = 0;
    i64 y = 0;
    i64 path = 0;
};

struct Path {
    i64 head = 0;
    std::vector<Tile> tiles;
    i64 gap = 0;
    i64 score = 0;
    i64 length() const { return static_cast<i64>(tiles.size()); }
    const Tile& last() const { return tiles.back(); }
};

struct TileRow {
    i64 tid = 0;
    i64 num = 0;
    i64 x = 0;
    i64 y = 0;
    i64 path = 0;
};

struct PathRow {
    i64 head = 0;
    i64 gap = 0;
    i64 score = 0;
    std::vector<i64> ids;
};

struct Snapshot {
    i64 cap = 0;
    i64 links = 0;
    std::vector<TileRow> tiles;
    std::vector<PathRow> paths;
};

struct Result {
    bool ok = false;
    std::vector<std::string> lines;
};

struct Registry {
    i64 cap = 0;
    std::unordered_map<i64, Tile> tiles;
    std::vector<Path> paths;
    i64 links = 0;
    void reset(i64 next_cap);
    bool is_full() const;
    Tile* find(i64 tid);
    void insert(const Tile& tile);
    Path* path_of(const Tile& tile);
    Snapshot snapshot() const;
    void restore(const Snapshot& snap);
};

struct Journal {
    std::deque<Snapshot> frames;
    void clear();
    i64 size() const;
    void record(const Snapshot& snap);
    bool replay(i64 count, Snapshot& out);
};

struct OperationEngine {
    Registry reg;
    Journal journal;
    Result do_init(i64 cap);
    Result do_add(i64 tid, i64 num, i64 x, i64 y);
    Result do_link(i64 tid, i64 nid);
    Result do_undo(i64 count);
    Result do_inspect(i64 tid);
};

std::vector<std::string> split_line(const std::string& raw);
bool parse_i64(const std::string& token, i64& out);
bool in_bounds(i64 value, ArgKind kind);
bool decode_args(const std::vector<std::string>& tokens, const std::vector<ArgKind>& kinds,
                 std::vector<i64>& out);
bool arity_ok(const std::vector<std::string>& tokens, std::size_t count);
std::string command_of(const std::vector<std::string>& tokens);

i64 score_of(i64 length, i64 gap);
bool chain_ok(i64 prev_num, i64 next_num);
void extend_path(Path& path, const Tile& tile);
bool compare_paths(const Path& left, const Path& right);

std::vector<const Path*> select_window(const std::vector<Path>& paths, i64 lo, i64 hi,
                                       i64 min_len);
std::vector<const Path*> top_ranked(const std::vector<Path>& paths, i64 k);

struct Summary {
    i64 paths = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 best = 0;
};
std::vector<i64> sorted_lengths(const std::vector<Path>& paths);
i64 mean_of(const std::vector<i64>& vals);
i64 median_of(const std::vector<i64>& vals);
i64 percentile_of(const std::vector<i64>& vals, i64 pct);
Summary summarize(const std::vector<Path>& paths);
std::string render_path(const Path& path);
std::vector<std::string> render_rows(const std::vector<const Path*>& rows);

}  // namespace engine

#endif
