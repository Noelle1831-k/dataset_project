#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <set>
#include <map>
#include <optional>
#include <utility>
#include <limits>
#include <cstdint>
#include <cstdio>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <iostream>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct CommandError {
    Status status;
    std::string code;
};

[[noreturn]] void fail(Status status, const std::string &code);

std::vector<std::string> tokenize(const std::string &raw);
std::string parse_id(const std::string &value);
std::string parse_text(const std::string &value, const std::string &code = "BAD_VALUE");
i64 parse_integer(const std::string &value,
                  i64 minimum = std::numeric_limits<i64>::min(),
                  i64 maximum = std::numeric_limits<i64>::max());
std::pair<std::string, std::string> split_pair(const std::string &token);

constexpr int MAX_WORDS = 100000;
constexpr int MIN_PRIORITY = 1;
constexpr int MAX_PRIORITY = 5;

bool is_color(const std::string &value);
bool is_sort_field(const std::string &value);

struct Note {
    std::string ident;
    std::string title;
    std::string color;
    int priority = 1;
    int words = 0;
    int sequence = 0;
    bool active = true;
};

Note make_note(const std::string &ident, const std::string &title,
               const std::string &color, int priority, int words, int sequence);
i64 score_note(const Note &note, int outgoing, int incoming);

struct Registry {
    std::unordered_map<std::string, Note> notes;
    std::set<std::pair<std::string, std::string>> links;

    Note *get_any(const std::string &ident);
    const Note *get_any(const std::string &ident) const;
    Note *get_active(const std::string &ident);
    const Note *get_active(const std::string &ident) const;
    void add(const Note &note);
    std::vector<Note> active_notes() const;
    int active_count() const;
    void add_link(const std::string &source, const std::string &target);
    bool has_link(const std::string &source, const std::string &target) const;
    std::pair<int, int> degrees(const std::string &ident) const;
    bool linked(const std::string &ident) const;
    Registry snapshot() const;
};

struct Journal {
    explicit Journal(int cap = 512) : limit(cap) {}
    int limit;
    std::vector<Registry> states;
    void record(const Registry &registry);
    int depth() const;
    std::optional<Registry> rollback(int count);
};

struct Operations {
    Registry registry;
    Journal journal;
    int sequence = 0;

    Operations() = default;
    void commit();
    std::string create(const std::vector<std::string> &args);
    std::string update(const std::vector<std::string> &args);
    std::string remove(const std::vector<std::string> &args);
    std::string link(const std::vector<std::string> &args);
    std::string rollback(const std::vector<std::string> &args);
};

std::map<std::string, std::string> parse_options(
    const std::vector<std::string> &tokens,
    const std::vector<std::string> &allowed,
    const std::vector<std::string> &required = {});

struct Summary {
    i64 count = 0;
    i64 average = 0;
    i64 median = 0;
    i64 p90 = 0;
};

struct ScoreInfo {
    i64 score = 0;
    int outgoing = 0;
    int incoming = 0;
};

Summary summarize(const std::vector<Note> &notes);
ScoreInfo score_for(const Registry &registry, const Note &note);
std::string note_row(const Registry &registry, const Note &note);
std::string inspect_note(const Registry &registry, const std::string &ident);

std::map<std::string, std::string> parse_filter(const std::vector<std::string> &args);
bool matches(const Registry &registry, const Note &note,
             const std::map<std::string, std::string> &options);
std::vector<std::string> filter_notes(const Registry &registry,
                                      const std::vector<std::string> &args);

std::vector<std::string> dispatch(Operations &engine, const std::string &raw);
}  // namespace engine
