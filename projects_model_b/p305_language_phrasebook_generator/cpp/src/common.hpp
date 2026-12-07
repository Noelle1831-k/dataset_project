#ifndef PHRASEBOOK_COMMON_HPP
#define PHRASEBOOK_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <initializer_list>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
constexpr int MAX_BOOKS = 128;
constexpr int MAX_PHRASES = 16;
constexpr int MAX_JOURNAL = 256;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Phrase {
    int pid = 0;
    std::string text;
    std::string category;
    int level = 1;
    int attempts = 0;
    int correct = 0;
};

struct Book {
    std::string id;
    int level = 1;
    std::string goal;
    std::vector<Phrase> phrases;
    int next_pid = 1;
};

struct Fields {
    std::map<std::string, std::string> values;
    bool has(const std::string& key) const;
};

struct Decoded {
    bool blank = false;
    std::string command;
    Fields fields;
    std::string error;
};

struct Registry {
    std::unordered_map<std::string, Book> books;
    int count() const;
    bool add(const Book& book);
    Book* get(const std::string& id);
    const Book* get(const std::string& id) const;
    bool remove(const std::string& id);
    bool restore(const Book& book);
    std::vector<std::string> ids() const;
};

struct JournalEntry {
    std::string kind;
    std::string id;
    bool has_book = false;
    Book previous;
};

struct Journal {
    std::deque<JournalEntry> entries;
    int size() const;
    bool record(const std::string& kind, const Book* book, const std::string& id);
    int rollback(Registry& registry, int count);
};

struct Summary {
    int count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 maximum = 0;
    i64 minimum = 0;
};

Decoded decode_line(const std::string& raw);
std::optional<int> parse_int(const std::string& text);
bool is_word(const std::string& text, int limit = 12);
std::string require_fields(const Fields& fields,
                           std::initializer_list<const char*> allowed,
                           std::initializer_list<const char*> required);
Book make_book(const std::string& id, int level, const std::string& goal);
Book copy_book(const Book& book);
bool is_category(const std::string& value);
bool is_goal(const std::string& value);
Phrase* find_phrase(Book& book, int pid);
i64 mastery_bp(int correct, int attempts);
Summary summarize(const std::vector<i64>& scores);
std::string summary_line(const std::vector<i64>& scores);
std::vector<std::string> build_leaderboard(const Registry& registry, int top,
                                           const std::string& category, int level);
class OperationEngine {
public:
    std::vector<std::string> execute(const std::string& command,
                                     const Fields& fields, Registry& registry,
                                     Journal& journal);
};
}  // namespace engine
#endif
