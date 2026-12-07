#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using std::string;
using std::vector;

struct Fault {
    string code;
    explicit Fault(string value) : code(std::move(value)) {}
};

enum class Status { Ok, BadArg, NotFound, Empty };

extern const char *ID_ALPHABET;
extern const char *WORD_ALPHABET;

struct FieldMap {
    vector<std::pair<string, string>> entries;
    bool has(const string &key) const;
    string get(const string &key) const;
    size_t size() const;
};

struct ParsedLine {
    string command;
    vector<std::pair<string, string>> fields;
};

ParsedLine tokenize(const string &line);
FieldMap field_map(const vector<std::pair<string, string>> &fields);
i64 parse_int(const string &text);
i64 parse_range(const string &text, i64 low, i64 high);
string parse_word(const string &text, size_t low, size_t high, const string &alphabet, const string &code);
string parse_choice(const string &text, const vector<string> &choices, const string &code);

struct Experience {
    string ident;
    string name;
    string theme;
    string region;
    string status;
    i64 duration = 0;
    i64 cost = 0;
    i64 slots = 0;
    i64 rating_sum = 0;
    i64 rating_count = 0;
    i64 revenue = 0;
    i64 bookings = 0;
    i64 rating_bp() const;
    bool active() const;
    i64 apply_booking(i64 guests);
    i64 add_review(i64 rating);
};

Experience build_experience(const FieldMap &values);

struct UpdateValue {
    bool textual = false;
    i64 number = 0;
    string text;
};

UpdateValue validate_update(const string &key, const string &raw);

class Registry {
public:
    Experience *add(const Experience &exp);
    Experience *get(const string &ident);
    bool has(const string &ident) const;
    bool remove(const string &ident);
    vector<Experience> entries() const;
    size_t size() const;
    i64 total_slots() const;
    i64 total_cost() const;
    i64 total_revenue() const;

private:
    std::unordered_map<string, Experience> items_;
};

struct JournalEntry {
    string kind;
    string ident;
    Experience before;
    i64 guests = 0;
    i64 total = 0;
    i64 rating = 0;
};

class Journal {
public:
    void record_register(const string &ident);
    void record_update(const Experience &before);
    void record_remove(const Experience &before);
    void record_book(const string &ident, i64 guests, i64 total);
    void record_review(const string &ident, i64 rating);
    int undo(Registry &registry, int count);
    size_t depth() const;

private:
    void revert(Registry &registry, const JournalEntry &entry);
    std::deque<JournalEntry> entries_;
};

class OperationEngine {
public:
    bool handles(const string &command) const;
    vector<string> execute(const string &command, const FieldMap &fields);
    Registry &registry();
    const Registry &registry() const;

private:
    Experience &require_entity(const string &ident);
    vector<string> do_register(const FieldMap &values);
    vector<string> do_update(const FieldMap &values);
    vector<string> do_remove(const FieldMap &values);
    vector<string> do_book(const FieldMap &values);
    vector<string> do_review(const FieldMap &values);
    vector<string> do_rollback(const FieldMap &values);
    Registry registry_;
    Journal journal_;
};

struct FilterQuery {
    string theme;
    bool has_theme = false;
    i64 min_cost = 0;
    i64 max_cost = 0;
    i64 min_duration = 0;
    i64 max_duration = 0;
    string sort_key = "id";
    string order = "asc";
    i64 limit = 20;
};

FilterQuery parse_filter(const FieldMap &values);
vector<string> render_filter(const vector<Experience> &entries, const FieldMap &values);
vector<string> render_leaderboard(const vector<Experience> &entries, const FieldMap &values);

struct ReportStats {
    i64 count = 0;
    i64 active = 0;
    i64 paused = 0;
    i64 slots = 0;
    i64 capacity = 0;
    i64 cost = 0;
    i64 revenue = 0;
    i64 mean_cost = 0;
    i64 median_cost = 0;
    i64 p90_cost = 0;
    i64 mean_rating_bp = 0;
    i64 outliers = 0;
};

i64 median_cost(const vector<i64> &costs);
i64 percentile_cost(const vector<i64> &costs, int percent);
ReportStats compute_report(const vector<Experience> &entries);
vector<string> render_report(const vector<Experience> &entries);

class Router {
public:
    vector<string> dispatch(const string &line);
    OperationEngine &engine();

private:
    OperationEngine engine_;
};

}  // namespace engine

#endif
