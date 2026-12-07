#ifndef QUICKSEARCH_COMMON_HPP
#define QUICKSEARCH_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <iomanip>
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
using Pairs = std::map<std::string, std::string>;

struct SplitLine {
    bool blank = false;
    std::string command;
    std::vector<std::string> args;
};

struct Book {
    i64 id = 0;
    std::string title;
    std::string author;
    i64 year = 0;
    std::string genre;
    i64 words = 0;
    i64 rating = 0;
};

struct Outcome {
    bool ok = false;
    std::string error;
    std::vector<std::string> lines;
};

struct SearchSpec {
    std::string query;
    i64 limit = 5;
};

struct RankedBook {
    Book book;
    i64 score = 0;
};

struct FilterSpec {
    bool has_genre = false;
    std::string genre;
    bool has_year_min = false;
    i64 year_min = 0;
    bool has_year_max = false;
    i64 year_max = 0;
    bool has_min_words = false;
    i64 min_words = 0;
    bool has_max_words = false;
    i64 max_words = 0;
    bool has_min_rating = false;
    i64 min_rating = 0;
    std::string sort = "rating";
    std::string order = "desc";
    i64 limit = 20;
};

struct Stats {
    i64 count = 0;
    i64 mean_rating = 0;
    i64 median_year = 0;
    i64 p90_words = 0;
    i64 spread = 0;
};

inline Outcome fail(const std::string &error) {
    return Outcome{false, error, {}};
}

inline Outcome succeed(const std::vector<std::string> &lines) {
    return Outcome{true, "", lines};
}

SplitLine lex_parse_line(const std::string &raw);
bool lex_decode_pairs(const std::vector<std::string> &tokens, Pairs &pairs,
                      std::string &error);
bool lex_decode_int(const std::string &text, i64 low, i64 high, i64 &value,
                    std::string &error);
bool lex_valid_text(const std::string &value, std::size_t limit);
std::string lex_lower(const std::string &value);

bool dom_build_book(const Pairs &pairs, Book &book, std::string &error);
bool dom_update_book(const Book &book, const Pairs &pairs, Book &result,
                     std::string &error);
bool dom_valid_sort(const std::string &value);
bool dom_valid_order(const std::string &value);

class Registry {
public:
    void add(const Book &book);
    bool contains(i64 book_id) const;
    const Book *get(i64 book_id) const;
    void replace(const Book &book);
    bool remove(i64 book_id);
    std::vector<Book> all_books() const;
    std::size_t size() const;
    std::vector<Book> snapshot() const;
    void restore(const std::vector<Book> &snapshot);

private:
    std::unordered_map<i64, Book> books_;
};

class Journal {
public:
    void record(const Registry &registry);
    std::size_t depth() const;
    bool rollback(Registry &registry, i64 steps);
    void clear();

private:
    std::deque<std::vector<Book>> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Registry &registry();
    Journal &journal();
    Outcome register_book(const Pairs &pairs);
    Outcome update_book(const Pairs &pairs);
    Outcome remove_book(const Pairs &pairs);
    Outcome rollback(const Pairs &pairs);

private:
    Registry &registry_;
    Journal &journal_;
};

bool srch_parse_search(const Pairs &pairs, SearchSpec &spec, std::string &error);
std::vector<RankedBook> srch_search(const std::vector<Book> &books,
                                    const std::string &query, i64 limit);
bool srch_parse_filter(const Pairs &pairs, FilterSpec &spec, std::string &error);
std::vector<Book> srch_filter(const std::vector<Book> &books,
                              const FilterSpec &spec);

Stats met_evaluate(const std::vector<Book> &books);
std::string met_render_book(const Book &book, i64 score);
std::string met_render_stats(const Stats &stats);
std::string met_render_header(const std::string &kind, i64 count);
}  // namespace engine

#endif
