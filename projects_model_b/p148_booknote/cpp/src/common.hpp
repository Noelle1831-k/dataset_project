#pragma once
#include <algorithm>
#include <cctype>
#include <cinttypes>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, Syntax, UnknownCommand, Arg, Range, Exists, NotFound, NoBook, HasNotes, EmptyJournal };

struct ParsedLine {
    Status status = Status::Ok;
    bool blank = false;
    std::string command;
    std::map<std::string, std::string> args;
};

struct Book {
    std::string id;
    std::string title;
    std::string author;
    std::string topic;
    i64 pages = 0;
};

struct Note {
    std::string id;
    std::string book;
    i64 chapter = 0;
    std::string kind;
    std::string text;
    i64 weight = 0;
};

struct Counts {
    i64 books = 0;
    i64 notes = 0;
};

struct BookStats {
    i64 notes = 0;
    i64 chars = 0;
    i64 highlights = 0;
    i64 avg_chars = 0;
    i64 weighted = 0;
    i64 avg_weight_bp = 0;
    i64 score = 0;
    i64 max_chapter = 0;
};

struct RankRow {
    i64 score = 0;
    std::string id;
    i64 notes = 0;
    i64 chars = 0;
};

void check(Status status);
bool has_arg(const std::map<std::string, std::string>& args, const std::string& key);
void reject_unknown(const std::map<std::string, std::string>& args,
                    std::initializer_list<std::string> allowed);
std::string ascii_lower(std::string value);
std::string ascii_upper(std::string value);
std::string status_text(Status status);
ParsedLine lex_parse(const std::string& line);
Status lex_int(const std::string& value, i64& out);
Status lex_require(const std::map<std::string, std::string>& args, const std::string& key,
                   std::string& out);
Status lex_id(const std::string& value, char prefix, std::string& out);
Status lex_word(const std::map<std::string, std::string>& args, const std::string& key,
                std::string& out, std::size_t limit = 48);
Status lex_word_default(const std::map<std::string, std::string>& args, const std::string& key,
                        const std::string& fallback, std::string& out, std::size_t limit = 48);
Status lex_within(i64 value, i64 low, i64 high);

Status dom_book(const std::map<std::string, std::string>& args, Book& out);
Status dom_note(const std::map<std::string, std::string>& args, const Book& book, Note& out);
i64 dom_chars(const Note& note);

class Registry {
public:
    std::vector<Book> books;
    std::vector<Note> notes;
    i64 mutations = 0;

    Book* find_book(const std::string& id);
    Note* find_note(const std::string& id);
    std::vector<Note> notes_for(const std::string& book_id) const;
    void add_book(const Book& book);
    void add_note(const Note& note);
    bool replace_book(const Book& book);
    bool replace_note(const Note& note);
    bool drop_book(const std::string& id);
    bool drop_note(const std::string& id);
    i64 max_chapter(const std::string& book_id) const;
    Counts counts() const;
};

class Journal {
    struct Entry {
        std::string kind;
        Book book;
        Note note;
        bool has_book = false;
        bool has_note = false;
    };
    std::vector<Entry> entries_;
    std::size_t capacity_;
public:
    explicit Journal(std::size_t capacity = 1024);
    i64 depth() const;
    bool full() const;
    void record(const std::string& kind, const Book* book, const Note* note);
    void replay(Registry& registry, i64 steps);
};

class OperationEngine {
    void reserve();
    std::vector<std::string> update_book(const std::string& id,
                                         const std::map<std::string, std::string>& args);
    std::vector<std::string> update_note(const std::string& id,
                                         const std::map<std::string, std::string>& args);
    std::vector<std::string> remove_book(const std::string& id);
    std::vector<std::string> remove_note(const std::string& id);
public:
    Registry& registry;
    Journal& journal;
    OperationEngine(Registry& registry_ref, Journal& journal_ref);
    std::vector<std::string> register_book(const std::map<std::string, std::string>& args);
    std::vector<std::string> add_note(const std::map<std::string, std::string>& args);
    std::vector<std::string> update(const std::map<std::string, std::string>& args);
    std::vector<std::string> remove(const std::map<std::string, std::string>& args);
    std::vector<std::string> rollback(const std::map<std::string, std::string>& args);
};

namespace srch {
std::vector<std::string> search_notes(const Registry& registry,
                                      const std::map<std::string, std::string>& args);
}

namespace met {
BookStats book_stats(const Book& book, const std::vector<Note>& notes);
std::vector<RankRow> rank(const Registry& registry, i64 limit);
std::vector<std::string> report(const Registry& registry,
                                const std::map<std::string, std::string>& args);
}
}
