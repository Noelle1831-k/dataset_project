#ifndef BOOKWORM_APP_HPP
#define BOOKWORM_APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

enum {
    MAX_BOOKS = 2000,
    MAX_ID_LEN = 24,
    MAX_TEXT_LEN = 40,
    MAX_TAGS = 4,
    MAX_TAG_LEN = 16,
    HISTORY_LIMIT = 500,
    OK = 0,
    BAD_TYPE = 1,
    BAD_RANGE = 2,
    BAD_TAG = 3
};

#define ERR_SYNTAX "ERR SYNTAX"
#define ERR_ARG_COUNT "ERR ARG_COUNT"
#define ERR_BAD_ID "ERR BAD_ID"
#define ERR_BAD_FIELD "ERR BAD_FIELD"
#define ERR_BAD_VALUE "ERR BAD_VALUE"
#define ERR_BAD_MODE "ERR BAD_MODE"
#define ERR_BAD_RANGE "ERR BAD_RANGE"
#define ERR_DUP_ID "ERR DUP_ID"
#define ERR_NOT_FOUND "ERR NOT_FOUND"
#define ERR_LIMIT "ERR LIMIT"
#define ERR_EMPTY_HISTORY "ERR EMPTY_HISTORY"

struct Book {
    std::string id;
    std::string title;
    std::string author;
    int year;
    int pages;
    int rating;
    std::vector<std::string> tags;
};

struct Store {
    std::map<std::string, Book> books;
    int capacity;
};

struct Entry {
    std::string op;
    std::string id;
    bool has_old;
    Book old;
};

struct History {
    std::vector<Entry> entries;
    int limit;
};

struct ParsedInt {
    int code;
    int value;
};

struct Token {
    bool ok;
    std::string command;
    std::string rest;
};

struct FieldValue {
    int code;
    std::string text;
    int number;
    std::vector<std::string> tags;
};

struct QueryParse {
    bool ok;
    std::string error;
    std::string text;
};

struct MutationResult {
    bool ok;
    std::string message;
};

struct Stats {
    int count;
    int total_pages;
    int avg_rating;
    int median_pages;
    int min_year;
    int max_year;
    std::string top_tag;
};

std::string trim(const std::string& value);
std::string lower_copy(const std::string& value);
bool is_ascii_printable(const std::string& value);
bool valid_id(const std::string& value);
bool valid_text(const std::string& value);
bool valid_tag(const std::string& value);
Token tokenize_line(const std::string& line);
bool split_fields(const std::string& rest, int expected, std::vector<std::string>& out);
ParsedInt parse_int(const std::string& value, int low, int high);
bool parse_tags(const std::string& value, std::vector<std::string>& out);
FieldValue parse_field(const std::string& field, const std::string& value);
QueryParse parse_query(const std::string& mode, const std::string& query);
std::string code_error(int code);

void store_init(Store& lib);
int store_count(const Store& lib);
bool store_full(const Store& lib);
bool store_has(const Store& lib, const std::string& id);
Book* store_get(Store& lib, const std::string& id);
bool store_insert(Store& lib, const Book& book);
bool store_drop(Store& lib, const std::string& id);
void store_reinsert(Store& lib, const Book& book);
std::vector<Book> store_all(const Store& lib);
std::string tag_str(const Book& book);

MutationResult add_book(Store& lib, History& hist, const std::string& rest);
MutationResult update_book(Store& lib, History& hist, const std::string& rest);
MutationResult delete_book(Store& lib, History& hist, const std::string& rest);

void history_init(History& hist);
void history_push(History& hist, const Entry& entry);
void history_record_add(History& hist, const Book& book);
void history_record_update(History& hist, const std::string& id, const Book& old_book);
void history_record_delete(History& hist, const Book& book);
bool history_pop(History& hist, Entry& out);
MutationResult perform_undo(Store& lib, History& hist);

bool match_text(const std::string& haystack, const std::string& needle);
bool book_matches(const Book& book, const std::string& mode, const std::string& query);
std::vector<Book> search_books(const Store& lib, const std::string& mode, const std::string& query);
std::vector<Book> filter_by_tag(const Store& lib, const std::string& tag);
bool select_tag(const Store& lib, const std::string& tag, std::vector<Book>& out);

int score_book(const Book& book);
bool book_less(const Book& left, const Book& right);
std::vector<Book> rank_books(std::vector<Book> books);
std::vector<Book> top_books(std::vector<Book> books, int limit);

std::string format_book(const Book& book);
int median_pages(std::vector<int> pages);
std::string top_tag(const std::vector<Book>& books);
Stats compute_stats(const std::vector<Book>& books);
std::string format_stats(const Stats& stats);

#endif
