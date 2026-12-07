#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;
constexpr int MAX_PARTS = 11;
constexpr int MAX_TOKEN = 64;
constexpr std::size_t MAX_HISTORY = 1024;

enum class Status { Ok, BadArg, NotFound, Empty, Conflict, Syntax };

struct Story {
    std::string story_id;
    std::string title;
    std::string theme;
    i64 pages = 0;
    i64 min_age = 0;
    i64 max_age = 0;
    std::string status = "draft";
    i64 rating_total = 0;
    i64 rating_count = 0;
};

struct Pair {
    std::string key;
    std::string value;
};
using Pairs = std::vector<Pair>;

struct Criteria {
    bool has_theme = false;
    std::string theme;
    bool has_status = false;
    std::string status;
    bool has_min_pages = false;
    i64 min_pages = 0;
    bool has_max_pages = false;
    i64 max_pages = 0;
    bool has_age = false;
    i64 age = 0;
};

struct JournalEntry {
    std::string action;
    std::string story_id;
    bool has_before = false;
    Story before;
    Story after;
};

bool lex_split_line(const std::string& line, std::vector<std::string>& tokens);
bool lex_decode_pairs(const std::vector<std::string>& tokens, Pairs& pairs);
bool lex_parse_int(const std::string& text, i64& value);
bool lex_valid_ident(const std::string& text, std::size_t maximum);
bool lex_in_range(i64 value, i64 low, i64 high);
bool lex_missing(const Pairs& pairs, const std::string& key);
const std::string* lex_value(const Pairs& pairs, const std::string& key);

bool dom_valid_theme(const std::string& theme);
bool dom_valid_status(const std::string& status);
i64 dom_score(const Story& story);
Story dom_build_story(const std::string& story_id, const std::string& title,
                      const std::string& theme, i64 pages, i64 min_age,
                      i64 max_age);
Story dom_update_story(const Story& story, const std::string& field,
                       const std::string& raw);
Story dom_add_rating(const Story& story, i64 stars);

class Registry {
public:
    bool contains(const std::string& story_id) const;
    Story* find(const std::string& story_id);
    const Story* find(const std::string& story_id) const;
    void add(const Story& story);
    bool remove(const std::string& story_id, Story& removed);
    void restore(const Story& story);
    i64 active_count() const;
    std::vector<Story> all_stories() const;

private:
    std::map<std::string, Story> items_;
};

class Journal {
public:
    void record(const std::string& action, const std::string& story_id,
                const Story& before, bool has_before, const Story& after);
    bool undo(Registry& registry, i64 count);
    std::size_t size() const;

private:
    std::deque<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    std::vector<std::string> register_story(const Pairs& pairs);
    std::vector<std::string> update(const Pairs& pairs);
    std::vector<std::string> remove_story(const Pairs& pairs);
    std::vector<std::string> rate(const Pairs& pairs);
    std::vector<std::string> rollback(const Pairs& pairs);

private:
    Registry& registry_;
    Journal& journal_;
};

bool ops_accepted_keys(const std::string& command, const Pairs& pairs);

bool srch_parse_filter(const Pairs& pairs, Criteria& criteria);
std::vector<Story> srch_filter(Registry& registry, const Criteria& criteria);
std::vector<Story> srch_leaderboard(Registry& registry, i64 limit);

std::string met_format_story(const Story& story, const std::string& prefix);
std::string met_format_rank(i64 position, const Story& story);
std::string met_build_report(const std::vector<Story>& stories);

}  // namespace engine
