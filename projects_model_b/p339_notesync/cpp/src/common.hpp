#pragma once
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
inline constexpr i64 MAX_WORDS = 1000000000LL;
inline constexpr i64 MAX_TOP = 100;
inline constexpr std::size_t MAX_IDENT = 32;
inline constexpr std::size_t MAX_COLLABORATORS = 8;
inline constexpr i64 SHORT_LIMIT = 100;
inline constexpr i64 LONG_LIMIT = 1000;
inline constexpr const char *ACTIVE = "active";
inline constexpr const char *DELETED = "deleted";

enum class Status { Ok, BadArg, NotFound, Empty };

class ProtocolError : public std::runtime_error {
public:
    std::string code;
    explicit ProtocolError(const std::string &value)
        : std::runtime_error(value), code(value) {}
};

struct Line {
    std::string command;
    std::vector<std::string> tokens;
    bool present = false;
};

struct Note {
    std::string note_id;
    std::string owner;
    std::string tag;
    i64 words = 0;
    i64 version = 1;
    std::vector<std::string> collaborators;
    std::string status = ACTIVE;
};

struct Revision {
    i64 version = 0;
    i64 words = 0;
    std::string tag;
    std::string owner;
    std::vector<std::string> collaborators;
    std::string actor;
    std::string action;
};

struct Counters {
    i64 active = 0;
    i64 deleted = 0;
    i64 owners = 0;
    i64 words = 0;
};

struct OwnerRow {
    std::string owner;
    i64 notes = 0;
    i64 words = 0;
};

struct Summary {
    i64 active = 0;
    i64 deleted = 0;
    i64 owners = 0;
    i64 total_words = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
};

bool tokenize(const std::string &raw, Line &line);
std::string parse_identifier(const std::string &text, const std::string &code = "ARG");
i64 parse_integer(const std::string &text, i64 low, i64 high,
                  const std::string &code = "TYPE");
std::map<std::string, std::string> parse_options(
    const std::vector<std::string> &tokens, std::initializer_list<std::string> allowed);
void parse_exact(const std::vector<std::string> &tokens, std::size_t count);

std::string size_policy(i64 words);
bool is_active(const Note &note);
Note make_note(const std::string &note_id, const std::string &owner,
               const std::string &tag, i64 words);
void add_collaborator(Note &note, const std::string &actor);
std::string collaborators_text(const Note &note);
void assert_note(const Note &note);

class Registry {
public:
    void add(const Note &note);
    Note &lookup(const std::string &note_id, bool include_deleted = false);
    bool contains(const std::string &note_id) const;
    void tombstone(Note &note);
    void revive(Note &note);
    void set_content(Note &note, i64 words, const std::string &tag,
                     const std::string &owner);
    std::vector<Note> active_notes() const;
    std::vector<Note> owner_notes(const std::string &owner) const;
    Counters counters() const;
private:
    void attach(const Note &note);
    void detach(const Note &note);
    std::map<std::string, Note> notes_;
    std::map<std::string, std::set<std::string>> owners_;
    std::map<std::string, std::set<std::string>> tags_;
    i64 active_ = 0;
    i64 deleted_ = 0;
    i64 total_words_ = 0;
};

class JournalLog {
public:
    Revision record(const Note &note, const std::string &actor,
                    const std::string &action);
    void event(const Note &note, const std::string &action);
    const std::vector<Revision> &revisions(const std::string &note_id) const;
    std::size_t count(const std::string &note_id) const;
    Revision select_revision(const Note &note, i64 version) const;
    std::size_t event_total() const;
private:
    std::map<std::string, std::vector<Revision>> history_;
    std::vector<std::pair<std::string, std::string>> events_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::string create(const std::string &note_id, const std::string &owner,
                       i64 words, const std::string &tag);
    std::string edit(const std::string &note_id, i64 delta,
                     const std::string &actor);
    std::string share(const std::string &note_id, const std::string &actor);
    std::string remove(const std::string &note_id);
    std::string restore(const std::string &note_id, i64 version);
private:
    Registry &registry_;
    JournalLog &journal_;
};

std::vector<Note> filter_notes(const std::vector<Note> &notes,
                               const std::optional<std::string> &owner,
                               const std::optional<std::string> &tag,
                               const std::optional<i64> &min_words,
                               const std::string &sort_key,
                               const std::string &order,
                               const std::optional<i64> &top);
std::vector<OwnerRow> owner_leaderboard(const std::vector<Note> &notes,
                                        const std::optional<i64> &top);

Summary evaluate_summary(const std::vector<Note> &notes, i64 deleted);
std::string format_stats(const std::vector<Note> &notes, i64 deleted);
std::string format_note(const Note &note);
std::string format_history(const Revision &revision);
std::string format_filter(std::size_t count);
std::vector<std::string> format_ranks(const std::vector<OwnerRow> &rows, i64 limit);
}  // namespace engine
