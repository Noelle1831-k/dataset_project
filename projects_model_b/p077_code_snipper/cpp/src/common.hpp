#ifndef CODESNIPPER_COMMON_HPP
#define CODESNIPPER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <deque>
#include <exception>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok,
    BadArg,
    Syntax,
    BadLang,
    BadTags,
    DupId,
    NotFound,
    Empty,
    BadCmd,
    Capacity
};

inline const char *status_code(Status status) {
    switch (status) {
    case Status::BadArg: return "BAD_ARG";
    case Status::Syntax: return "SYNTAX";
    case Status::BadLang: return "BAD_LANG";
    case Status::BadTags: return "BAD_TAGS";
    case Status::DupId: return "DUP_ID";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::BadCmd: return "BAD_CMD";
    case Status::Capacity: return "CAPACITY";
    default: return "OK";
    }
}

class CliError : public std::exception {
public:
    explicit CliError(Status value) : status(value) {}
    Status status;
    const char *what() const noexcept override { return status_code(status); }
};

[[noreturn]] inline void fail(Status status) { throw CliError(status); }

constexpr i64 MAX_ID = 1000000000LL;
constexpr i64 MAX_LINES = 1000000LL;
constexpr int MAX_TAGS = 8;
constexpr int TAG_MAX = 24;
constexpr int TITLE_MAX = 64;
constexpr int JOURNAL_MAX = 4096;

struct Fields {
    std::map<std::string, std::string> values;
    bool has(const std::string &key) const { return values.find(key) != values.end(); }
    const std::string &at(const std::string &key) const { return values.at(key); }
};

struct ParsedLine {
    std::string command;
    Fields fields;
};

struct Snippet {
    i64 ident = 0;
    std::string lang;
    std::string title;
    std::string tags;
    i64 lines = 0;
    int quality = 0;
};

struct Snapshot {
    i64 ident = 0;
    bool existed = false;
    Snippet snippet;
};

std::string trim_line(const std::string &raw);
std::vector<std::string> tokenize(const std::string &line);
i64 decode_int(const std::string &text, i64 minimum, i64 maximum);
ParsedLine parse_line(const std::string &line);
void reject_unknown(const Fields &fields, const std::vector<std::string> &allowed);
void require_fields(const Fields &fields, const std::vector<std::string> &required);
i64 get_int(const Fields &fields, const std::string &key, i64 minimum, i64 maximum);

std::string normalize_tags(const std::string &raw);
std::string validate_lang(const std::string &raw);
std::string validate_title(const std::string &raw);
Snippet build_snippet(const Fields &fields, i64 ident);
Snippet apply_update(const Snippet &old, const Fields &fields);
std::vector<std::string> tag_list(const Snippet &snippet);

class Repository {
public:
    bool contains(i64 ident) const;
    const Snippet *get(i64 ident) const;
    void put(const Snippet &snippet);
    void replace(const Snippet &old, const Snippet &fresh);
    bool remove(i64 ident);
    void restore(i64 ident, bool existed, const Snippet &snippet);
    std::vector<Snippet> list() const;
    std::size_t count() const;
    std::size_t lang_count() const;
    std::size_t tag_count() const;

private:
    void offer(const Snippet &snippet);
    void retract(const Snippet &snippet);
    std::unordered_map<i64, Snippet> items_;
    std::unordered_map<std::string, int> langs_;
    std::unordered_map<std::string, int> tags_;
};

class Journal {
public:
    void record(i64 ident, bool existed, const Snippet &snippet);
    bool take(i64 steps, std::vector<Snapshot> &out);
    std::size_t length() const;
    void clear();

private:
    std::deque<Snapshot> entries_;
};

class OperationEngine {
public:
    explicit OperationEngine(Repository &registry, Journal &journal);
    std::string register_snippet(const Fields &fields);
    std::string update_snippet(const Fields &fields);
    std::string remove_snippet(const Fields &fields);
    std::string rollback(const Fields &fields);

private:
    Repository &registry_;
    Journal &journal_;
};

struct FilterQuery {
    std::optional<std::string> lang;
    std::optional<std::string> tag;
    i64 min_quality = 0;
    i64 max_lines = MAX_LINES;
    std::string sort = "quality";
    std::string order = "desc";
    i64 limit = -1;
};

struct FilterResult {
    std::size_t total = 0;
    std::vector<Snippet> rows;
};

struct RankResult {
    std::size_t total = 0;
    std::vector<Snippet> rows;
};

FilterQuery parse_filter(const Fields &fields);
FilterResult filter_items(const std::vector<Snippet> &items, const Fields &fields);
RankResult leaderboard(const std::vector<Snippet> &items, const Fields &fields);
std::string validate_tag(const std::string &raw);

std::string format_snippet(const Snippet &snippet);
std::string format_rank(std::size_t position, const Snippet &snippet);
std::string report_summary(const std::vector<Snippet> &items, const std::optional<std::string> &lang);

} // namespace engine

#endif
