#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, Syntax, BadArg, NotFound, Duplicate, Empty, Range, UnknownCmd };

const char *statusCode(Status status);

class EngineError : public std::exception {
public:
    explicit EngineError(Status status) : status_(status) {}
    Status status() const { return status_; }
    const char *what() const noexcept override { return statusCode(status_); }

private:
    Status status_;
};

struct Book {
    std::string bid;
    std::string title;
    std::string author;
    i64 year = 0;
    std::string genre;
    std::vector<std::string> keywords;
    i64 rating = 0;
    i64 pages = 0;
    std::string status = "available";
};

struct JournalEntry {
    i64 seq = 0;
    std::string op;
    std::string bid;
    bool hasBefore = false;
    Book before;
};

struct Query {
    std::optional<std::string> q;
    std::optional<std::string> genre;
    std::optional<std::string> status;
    std::optional<i64> yearMin;
    std::optional<i64> yearMax;
    std::optional<i64> ratingMin;
    std::optional<i64> ratingMax;
    std::optional<i64> pagesMin;
    std::optional<i64> pagesMax;
    std::string sort = "rating_desc";
    i64 limit = 50;
};

struct Metrics {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
    i64 pagesTotal = 0;
    std::string topGenre = "-";
    i64 topGenreHits = 0;
};

std::string trim(const std::string &text);
std::string toLower(std::string text);
std::vector<std::string> splitWs(const std::string &text);
std::pair<std::string, std::string> splitCommand(const std::string &line);
std::vector<std::string> splitPipe(const std::string &tail);
std::vector<std::pair<std::string, std::string>> parsePairs(
    const std::vector<std::string> &tokens, const std::vector<std::string> &allowed);
i64 parseInteger(const std::string &text, i64 low, i64 high, const std::string &name);
bool validId(const std::string &text);
std::vector<std::string> keywordList(const std::string &text);
const std::vector<std::string> &fieldKeys();
const std::vector<std::string> &sortKeys();

Book buildBook(const std::vector<std::string> &fields);
Book patchBook(const Book &book, const std::vector<std::pair<std::string, std::string>> &patch);
std::string renderBook(const Book &book);

class Registry {
public:
    void add(const Book &book);
    const Book *find(const std::string &bid) const;
    Book requireBook(const std::string &bid) const;
    void replace(const Book &book);
    Book remove(const std::string &bid);
    std::vector<Book> allBooks() const;
    i64 size() const;
    std::map<std::string, i64> genreCounts() const;

private:
    void retally(const std::string &genre, i64 delta);

    std::unordered_map<std::string, Book> books_;
    std::vector<std::string> order_;
    std::map<std::string, i64> genres_;
};

class JournalLog {
public:
    i64 record(const std::string &op, const std::string &bid, const Book *before);
    std::pair<i64, std::vector<std::string>> replay(Registry &registry, i64 steps);
    std::vector<std::string> history(i64 limit) const;
    i64 pending() const;

private:
    std::deque<JournalEntry> entries_;
    i64 seq_ = 0;
};

class OperationEngine {
public:
    explicit OperationEngine(Registry &registry, JournalLog &journal);
    std::string registerBook(const Book &book);
    std::string update(const std::string &bid, const std::vector<std::pair<std::string, std::string>> &patch);
    std::string remove(const std::string &bid);
    std::pair<i64, std::vector<std::string>> rollback(i64 steps);
    std::pair<i64, i64> usage() const;

private:
    Registry &registry_;
    JournalLog &journal_;
    i64 mutations_ = 0;
};

Query parseQuery(const std::vector<std::string> &tokens);
bool matches(const Book &book, const Query &query);
bool bookLess(const Book &left, const Book &right, const std::string &mode);
std::vector<std::string> runSearch(const Registry &registry, const std::vector<std::string> &tokens);
std::vector<std::string> runLeaderboard(const Registry &registry, const std::vector<std::string> &tokens);

i64 nearestRank(const std::vector<i64> &sortedValues, i64 rank);
i64 medianOf(const std::vector<i64> &sortedValues);
Metrics evaluateMetrics(const std::vector<Book> &books);
std::vector<std::string> renderMetrics(const Metrics &metrics);
std::vector<Book> selectPopulation(const std::vector<Book> &books, const std::vector<std::string> &tokens);

}  // namespace engine
