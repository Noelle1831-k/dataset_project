#ifndef SECRET_NOTE_COMMON_HPP
#define SECRET_NOTE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 MIN_ID = 1;
constexpr i64 MAX_ID = 99999999;
constexpr int MIN_PRIORITY = 0;
constexpr int MAX_PRIORITY = 100;
constexpr int MIN_STEPS = 1;
constexpr int MAX_STEPS = 1000;
constexpr std::size_t MAX_NOTEBOOK = 16;
constexpr std::size_t MAX_TITLE = 24;
constexpr std::size_t MAX_BODY = 40;
constexpr std::size_t MAX_TOKEN = 80;
constexpr std::size_t MAX_TOKENS = 12;

struct Note {
    i64 id = 0;
    std::string notebook;
    std::string title;
    std::string body;
    int priority = 0;
    int rev = 1;
};

enum class Status { Ok = 0, BadArg, NotFound, Empty, Exists, Range };

struct Result {
    bool ok = false;
    std::vector<std::string> lines;
};

struct Parsed {
    std::string command;
    std::vector<std::string> args;
};

namespace lexer {
bool tokenize(const std::string &line, std::vector<std::string> &tokens,
              std::string &error);
bool decode_int(const std::string &token, i64 &value);
bool token_ok(const std::string &token, std::size_t limit);
bool is_stop_word(const std::string &word);
bool parse_command(const std::string &line, Parsed &parsed, bool &blank,
                   std::string &error);
}

namespace domain {
bool note_fields_ok(const std::string &notebook, const std::string &title,
                    const std::string &body, int priority);
std::optional<Note> make_note(i64 id, const std::string &notebook,
                              const std::string &title,
                              const std::string &body, int priority);
std::optional<Note> edited_note(const Note &previous, const std::string &title,
                                const std::string &body, int priority);
std::string cipher_body(const std::string &body);
i64 cipher_checksum(const std::string &body);
bool is_sort(const std::string &order);
}

class Registry {
public:
    bool add(const Note &note);
    bool restore(const Note &note);
    bool replace(const Note &note);
    const Note *get(i64 id) const;
    bool contains(i64 id) const;
    bool was_used(i64 id) const;
    std::optional<Note> remove(i64 id);
    std::size_t size() const;
    std::vector<Note> all_notes() const;
    int notebook_count(const std::string &name) const;

private:
    std::unordered_map<i64, Note> notes_;
    std::unordered_set<i64> used_ids_;
    std::map<std::string, int> notebooks_;
    void adjust_notebook(const std::string &name, int delta);
};

enum class JournalKind { Add, Edit, Delete };

struct JournalEntry {
    JournalKind kind;
    Note note;
};

class Journal {
public:
    void record(JournalKind kind, const Note &note);
    std::size_t size() const;
    bool can_replay(int steps) const;
    bool pop(JournalEntry &entry);
    std::optional<JournalKind> last_kind() const;
    void clear();

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Result add(const std::vector<std::string> &args);
    Result edit(const std::vector<std::string> &args);
    Result remove(const std::vector<std::string> &args);
    Result undo(const std::vector<std::string> &args);
    Registry &registry();

private:
    Registry &registry_;
    Journal &journal_;
    Result integer(const std::string &token, i64 &value) const;
};

namespace search {
std::vector<Note> filter_notes(const std::vector<Note> &notes,
                               const std::string &notebook,
                               int min_priority);
std::vector<Note> sort_notes(const std::vector<Note> &notes,
                             const std::string &order);
std::vector<Note> rank_notes(const std::vector<Note> &notes, int limit);
std::optional<Note> best_by_notebook(const std::vector<Note> &notes,
                                     const std::string &notebook);
std::vector<Note> range_scan(const std::vector<Note> &notes, int low,
                             int high);
}

namespace metrics {
struct Summary {
    int count;
    i64 mean;
    int median;
    int low;
    int high;
    int spread;
};
Summary summary(const std::vector<Note> &notes);
std::string render_stats(const std::vector<Note> &notes);
std::string render_note(const Note &note);
std::string render_list_note(const Note &note);
std::string render_rank(int rank, const Note &note);
std::vector<std::string> build_report(const std::vector<Note> &notes,
                                      const std::vector<Note> &shown);
}

}  // namespace engine

#endif
