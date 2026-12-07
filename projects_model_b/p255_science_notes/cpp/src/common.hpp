#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::map<std::string, std::string>;
constexpr i64 MAX_WORDS = 250000;
constexpr int MAX_TAGS = 4;

enum class Status { Ok, Syntax, BadArg, Range, NotFound, Duplicate, Internal };
struct Fault { Status status; };
std::string code_name(Status status);

struct Parsed { std::string command; Args args; bool stop = false; };
Parsed tokenize(const std::string& line);
void allow_keys(const Args& args, std::initializer_list<const char*> allowed);
std::string require_arg(const Args& args, const std::string& key);
i64 int_arg(const Args& args, const std::string& key, std::optional<i64> fallback, i64 low, i64 high);
std::string enum_arg(const Args& args, const std::string& key,
                     std::initializer_list<const char*> allowed, std::optional<std::string> fallback);
std::string token_arg(const Args& args, const std::string& key, std::optional<std::string> fallback);

struct Book { std::string book, subject, title; };
struct Note {
    std::string nid, book, kind;
    i64 words = 0;
    std::vector<std::string> tags;
    int bookmark = 0, highlight = 0;
};
const std::vector<std::string>& kinds();
const std::vector<std::string>& sorts();
bool is_word(const std::string& value, size_t limit);
Book make_book(const std::string& book, const std::string& subject, const std::string& title);
Note make_note(const std::string& nid, const std::string& book, const std::string& kind,
               i64 words, const std::vector<std::string>& tags, int bookmark, int highlight);
std::vector<std::string> parse_tags(const std::string& raw);
i64 note_score(const Note& note);
std::string format_tags(const std::vector<std::string>& tags);

struct Registry {
    std::unordered_map<std::string, Book> books;
    std::unordered_map<std::string, Note> notes;
    void add_book(Book book);
    void add_note(Note note);
    void remove_note(const std::string& nid);
    Book* find_book(const std::string& key);
    const Book* find_book(const std::string& key) const;
    Note* find_note(const std::string& nid);
    size_t book_count() const;
    size_t note_count() const;
};
struct Journal {
    std::deque<Registry> states;
    size_t limit = 64;
    size_t depth() const;
    bool empty() const;
    void record(const Registry& repo);
    size_t rollback(Registry& repo, size_t steps);
};
struct OperationEngine {
    Registry repo;
    Journal journal;
    i64 rev = 0;
    std::vector<std::string> create(const Args& args);
    std::vector<std::string> note(const Args& args);
    std::vector<std::string> update(const Args& args);
    std::vector<std::string> remove(const Args& args);
    std::vector<std::string> rollback(const Args& args);
};
std::string selector(const Args& args, const std::string& key, const std::string& fallback);
std::vector<const Note*> scan_notes(const Registry& repo, const std::string& book,
                                    const std::string& kind, const std::string& tag,
                                    i64 minimum, i64 maximum);
std::vector<const Note*> order_notes(std::vector<const Note*> rows, const std::string& sort_key);
std::vector<std::string> query_filter(const Registry& repo, const Args& args);
std::vector<std::string> query_top(const Registry& repo, const Args& args);
std::vector<std::string> query_stats(const Registry& repo, const Args& args);
}  // namespace engine
