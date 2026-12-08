#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int MIN_BLOCK = 2;
constexpr int DEFAULT_MIN_BLOCK = 3;
constexpr int MAX_MIN_BLOCK = 32;
constexpr int MAX_TOKENS = 64;
constexpr int MAX_FILES = 40;
constexpr int MAX_BLOCK_RECORDS = 4096;
constexpr int MAX_HISTORY = 256;
constexpr int MAX_TOKEN_POOL = 2048;
constexpr int NAME_WIDTH = 32;

enum class Status {
    Ok = 0,
    Syntax,
    BadArg,
    Range,
    NotFound,
    Duplicate,
    Empty,
    NoScan,
};

struct Fault {
    Status status;
};

struct SourceFile {
    std::string name;
    std::vector<int> token_ids;
};

struct Block {
    int length = 0;
    std::string a_name;
    int a_line = 0;
    std::string b_name;
    int b_line = 0;
    std::string first_token;
};

struct ScanResult {
    std::vector<Block> blocks;
    bool truncated = false;
};

// lexer.cpp
std::vector<std::string> tokenize(const std::string &line);
i64 parse_int(const std::string &raw, i64 low, i64 high);
std::string parse_name(const std::string &raw);
std::vector<std::string> parse_tokens(const std::string &raw, int max_count);
void read_pairs(const std::vector<std::string> &args,
                const std::vector<std::string> &allowed,
                const std::vector<std::string> &required,
                std::unordered_map<std::string, std::string> &fields);
i64 parse_optional(const std::unordered_map<std::string, std::string> &fields,
                   const std::string &key, i64 fallback, i64 low, i64 high);

// domain.cpp
SourceFile make_source_file(const std::string &name,
                            const std::vector<int> &token_ids);
std::string render_block(const Block &block);
bool block_less(const Block &left, const Block &right);

// registry.cpp
class Repository {
public:
    bool intern(const std::string &word, int &ident);
    std::string word(int ident) const;
    int size() const;
    bool has(const std::string &name) const;
    const SourceFile *get(const std::string &name) const;
    std::vector<std::string> names() const;
    std::vector<SourceFile> files_in_order() const;
    bool add(const SourceFile &entry);
    bool drop(const std::string &name);
    bool set_tokens(const std::string &name, const std::vector<int> &token_ids);
    void restore(const SourceFile &entry);
    i64 total_tokens() const;

private:
    std::unordered_map<std::string, SourceFile> files_;
    std::unordered_map<std::string, int> pool_;
    std::deque<std::string> words_;
};

// journal.cpp
class JournalLog {
public:
    void record(const std::string &kind, const std::string &name,
                const std::vector<int> &previous_ids);
    int depth() const;
    int rollback(int count, Repository &repo);
    std::vector<std::string> kinds() const;

private:
    struct Entry {
        std::string kind;
        std::string name;
        std::vector<int> previous;
    };
    std::deque<Entry> entries_;
};

// search.cpp
ScanResult detect_blocks(const std::vector<SourceFile> &files, int min_len,
                         int limit, const Repository &repo);
std::vector<Block> filter_blocks(const std::vector<Block> &blocks,
                                 const std::string &name, int min_len);
std::vector<Block> top_blocks(const std::vector<Block> &blocks, int top);

// metrics.cpp
std::vector<std::string> summarize(const std::vector<SourceFile> &files,
                                   const std::vector<Block> &blocks);
i64 percentile_scaled(const std::vector<int> &ordered, int count);

// ops.cpp
class OperationEngine {
public:
    OperationEngine(Repository &repo, JournalLog &journal);
    std::vector<std::string> handle_register(
        const std::vector<std::string> &args);
    std::vector<std::string> handle_update(
        const std::vector<std::string> &args);
    std::vector<std::string> handle_remove(
        const std::vector<std::string> &args);
    std::vector<std::string> handle_scan(
        const std::vector<std::string> &args);
    std::vector<std::string> handle_filter(
        const std::vector<std::string> &args);
    std::vector<std::string> handle_report(
        const std::vector<std::string> &args);
    std::vector<std::string> handle_rollback(
        const std::vector<std::string> &args);
    std::vector<std::string> handle_metrics(
        const std::vector<std::string> &args);

private:
    std::vector<int> token_ids(const std::string &raw);
    void invalidate();

    Repository &repo_;
    JournalLog &journal_;
    std::vector<Block> blocks_;
    int scan_min_ = 0;
    bool truncated_ = false;
};

}  // namespace engine

#endif
