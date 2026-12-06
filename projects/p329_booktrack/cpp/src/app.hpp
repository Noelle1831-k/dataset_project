#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Book {
    std::string id;
    std::string title;
    std::string genre;
    int total;
    int priority;
    int pages_read;
    Book(const std::string &book_id, const std::string &book_title, int book_total,
         const std::string &book_genre, int book_priority);
    int status() const;
    std::string status_name() const;
    long long progress_bps() const;
};

struct Snapshot {
    std::vector<Book> books;
    long long goal;
};

struct Store {
    std::vector<Book> books;
    long long goal;
    Store();
    void add(const Book &book);
    Book *get(const std::string &book_id);
    bool remove(const std::string &book_id);
    int count() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
};

struct History {
    std::vector<Snapshot> stack;
    int limit;
    explicit History(int history_limit = 100);
    void record(const Snapshot &snapshot);
    int depth() const;
    int undo(Store &store);
};

struct ParseError {
    std::string code;
    explicit ParseError(const std::string &error_code) : code(error_code) {}
};

std::vector<std::string> split_line(const std::string &line);
long long parse_int(const std::string &token, long long low, long long high,
                    const std::string &code = "ERR ARG");
std::string parse_word(const std::string &token, const std::string &code = "ERR ARG");
std::string parse_status(const std::string &token);
std::string parse_field(const std::string &token);
void require_count(const std::vector<std::string> &tokens, size_t expected,
                   const std::string &code = "ERR SYNTAX");

std::vector<std::string> add_book(Store &store, History &history,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> log_progress(Store &store, History &history,
                                      const std::vector<std::string> &tokens);
std::vector<std::string> edit_book(Store &store, History &history,
                                   const std::vector<std::string> &tokens);
std::vector<std::string> delete_book(Store &store, History &history,
                                     const std::vector<std::string> &tokens);
long long set_goal(Store &store, History &history,
                   const std::vector<std::string> &tokens);

std::vector<Book> select_books(const Store &store, const std::string &status,
                               const std::string &genre);
std::vector<Book> sort_by_id(std::vector<Book> books);
std::string format_book(const Book &book);
std::vector<std::string> run_list(const Store &store,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> rank_books(const std::vector<Book> &books, int limit);
bool is_better(const Book &left, const Book &right);

std::vector<std::string> run_stats(Store &store, History &history,
                                   const std::vector<std::string> &tokens);
long long median_total(std::vector<int> values);
std::pair<std::string, long long> recommendation(const std::vector<Book> &books);

std::vector<std::string> undo_state(Store &store, History &history);
