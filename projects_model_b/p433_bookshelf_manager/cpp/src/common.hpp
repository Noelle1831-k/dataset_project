#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 MIN_YEAR = 1000;
constexpr i64 MAX_YEAR = 2100;
constexpr i64 MIN_RATING = 0;
constexpr i64 MAX_RATING = 5;
constexpr std::size_t MAX_ID = 24;
constexpr std::size_t MAX_SHELF = 16;
constexpr std::size_t MAX_NOTE = 32;
constexpr std::size_t MAX_TEXT = 40;

enum class Status { Ok = 0, BadArg, NotFound, Empty };

struct Book {
    std::string id;
    std::string title;
    std::string author;
    std::string shelf;
    std::string note;
    i64 year = MIN_YEAR;
    i64 rating = 0;
};

struct NumResult {
    bool ok = false;
    i64 value = 0;
    std::string error;
};

struct Decoded {
    bool ok = false;
    std::string error;
    std::map<std::string, std::string> fields;
};

struct BookResult {
    bool ok = false;
    std::string error;
    Book book;
};

struct LineResult {
    bool ok = false;
    std::string error;
    std::vector<std::string> lines;
};

struct Counters {
    i64 books = 0;
    i64 shelves = 0;
    i64 mutations = 0;
    i64 history = 0;
};

bool lex_valid_word(const std::string &value, std::size_t limit);
NumResult lex_parse_int(const std::string &value, i64 low, i64 high);
std::vector<std::string> lex_tokenize(const std::string &line);
Decoded lex_parse_kv(const std::vector<std::string> &tokens,
                     const std::vector<std::string> &allowed);
bool dom_has(const std::map<std::string, std::string> &fields, const std::string &key);
BookResult dom_build_book(const std::map<std::string, std::string> &fields);
BookResult dom_build_update(const Book &book,
                            const std::map<std::string, std::string> &fields);

class Registry {
public:
    const Book *find(const std::string &id) const;
    bool contains(const std::string &id) const;
    void put(const Book &book);
    bool erase(const std::string &id);
    void restore(const std::string &id, bool had, const Book &previous);
    std::vector<Book> all() const;
    i64 count() const;
    std::map<std::string, i64> shelf_counts() const;
    void clear();

private:
    std::unordered_map<std::string, Book> books_;
    std::map<std::string, std::set<std::string>> shelves_;
};

struct JournalEntry {
    std::string id;
    bool had = false;
    Book previous;
};

class Journal {
public:
    explicit Journal(std::size_t capacity = 1000);
    void record(const std::string &id, bool had, const Book &previous);
    i64 depth() const;
    void clear();
    i64 rollback(i64 steps, Registry &registry);
    std::vector<JournalEntry> recent(std::size_t limit) const;

private:
    std::deque<JournalEntry> entries_;
    std::size_t capacity_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::string register_book(const std::map<std::string, std::string> &fields);
    std::string update_book(const std::map<std::string, std::string> &fields);
    std::string remove_book(const std::map<std::string, std::string> &fields);
    Counters counters() const;

private:
    Registry &registry_;
    Journal &journal_;
    i64 mutations_ = 0;
};

LineResult srch_filter(const std::vector<Book> &books,
                       const std::map<std::string, std::string> &fields);
LineResult srch_leaderboard(const std::vector<Book> &books,
                            const std::map<std::string, std::string> &fields);
std::string srch_format_book(const Book &book);

std::vector<std::string> met_report(const Registry &registry, const Counters &counters);

}  // namespace engine
