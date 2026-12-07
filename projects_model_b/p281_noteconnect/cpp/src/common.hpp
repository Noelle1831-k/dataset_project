#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 kMinScore = 0;
constexpr i64 kMaxScore = 100;
constexpr i64 kAlertScore = 90;
constexpr i64 kMaxDepth = 8;
constexpr i64 kMaxTop = 20;

enum class Status { Ok, Syntax, BadArg, NotFound, Exists, Range, Unknown, Empty };

struct Note {
    std::string id;
    std::string title;
    std::string tag;
    i64 score = 0;
    std::set<std::string> links;
};

using NoteMap = std::map<std::string, Note>;
using Snapshot = std::vector<Note>;

struct Tokens {
    std::vector<std::string> items;
    Status status = Status::Ok;
    bool ok() const { return status == Status::Ok; }
};

struct Outcome {
    Status status = Status::Ok;
    std::vector<std::string> lines;
    bool ok() const { return status == Status::Ok; }
};

Outcome success(std::vector<std::string> lines);
Outcome failure(Status status);
std::string code_for(Status status);

Tokens lex_line(const std::string& line);
std::string trim_copy(const std::string& line);
bool valid_name(const std::string& token, std::size_t limit = 32);
Status parse_uint(const std::string& token, i64 low, i64 high, i64& value);
bool arity_is(const Tokens& tokens, std::size_t expected);
std::string command_name(const Tokens& tokens);

Note make_note(const std::string& id, const std::string& title,
               const std::string& tag, i64 score);
Status validate_score(i64 score);
Status link_notes(NoteMap& notes, const std::string& source,
                  const std::string& target);
void unlink_all(NoteMap& notes, const std::string& id);
Snapshot clone_notes(const NoteMap& notes);
bool should_alert(i64 score);

class Registry {
public:
    Registry() = default;
    bool has(const std::string& id) const;
    Note* get(const std::string& id);
    const Note* get(const std::string& id) const;
    void add(const Note& note);
    bool remove(const std::string& id);
    void restore(const Snapshot& snapshot);
    std::size_t count() const;
    std::size_t degree(const std::string& id) const;
    std::vector<std::string> neighbors(const std::string& id) const;
    std::vector<std::string> ids() const;
    NoteMap& notes() { return notes_; }
    const NoteMap& notes() const { return notes_; }

private:
    NoteMap notes_;
};

class Journal {
public:
    explicit Journal(std::size_t limit = 10000);
    void record(const Registry& registry);
    Status rollback(std::size_t steps, Registry& registry);
    std::size_t depth() const;
    void clear();

private:
    std::vector<Snapshot> history_;
    std::size_t limit_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    Outcome add(const std::string& id, const std::string& title,
                const std::string& tag, i64 score);
    Outcome link(const std::string& source, const std::string& target);
    Outcome update(const std::string& id, const std::string& tag, i64 score);
    Outcome remove(const std::string& id);
    Outcome rollback(std::size_t steps);
    Registry& registry;
    Journal& journal;
};

std::vector<Note> filter_notes(const Registry& registry, const std::string& tag,
                               i64 min_score);
void rank_notes(std::vector<Note>& notes);
std::vector<Note> top_notes(const std::vector<Note>& notes, std::size_t limit);

struct Traversal {
    std::size_t nodes = 0;
    std::size_t edges = 0;
    std::vector<std::pair<std::size_t, std::vector<std::string>>> levels;
};

Traversal traverse(const Registry& registry, const std::string& start, i64 depth);

struct Metrics {
    std::size_t count = 0;
    i64 avg = 0;
    i64 median = 0;
    i64 p90 = 0;
};

Metrics evaluate_metrics(const std::vector<Note>& notes);
std::vector<std::string> render_report(const std::vector<Note>& notes,
                                       std::size_t limit);

} // namespace engine
