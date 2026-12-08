#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, Syntax, BadArg, NotFound, Empty, Exists, Range, Unknown };

struct Outcome {
    Status status;
    std::vector<std::string> lines;

    explicit Outcome(Status state) : status(state) {}
    Outcome(Status state, std::vector<std::string> payload)
        : status(state), lines(std::move(payload)) {}
};

constexpr i64 SCORE_MIN = 0;
constexpr i64 SCORE_MAX = 10000;
constexpr i64 SIZE_MIN = 1;
constexpr i64 SIZE_CEIL = 1000000;
constexpr int TAGS_MAX = 4;
constexpr int TAG_LEN_MAX = 12;
constexpr int ID_LEN_MAX = 24;
constexpr int LIMIT_MAX = 50;
constexpr int LIMIT_DEFAULT = 10;
constexpr int ROLLBACK_MAX = 4096;
constexpr int JOURNAL_MAX = 4096;

struct Snippet {
    std::string sid;
    std::string lang;
    std::vector<std::string> tags;
    i64 score = 0;
    i64 size = 0;
    i64 version = 1;

    Snippet() = default;
    Snippet(std::string id, std::string language, std::vector<std::string> labels, i64 quality,
            i64 bytes_size, i64 revision)
        : sid(std::move(id)), lang(std::move(language)), tags(std::move(labels)), score(quality),
          size(bytes_size), version(revision) {}

    std::string stamp() const;
    std::string rank_row() const;
};

struct Query {
    std::string lang;
    std::string tag;
    bool has_lang = false;
    bool has_tag = false;
    i64 low = SCORE_MIN;
    i64 high = SCORE_MAX;
    std::string sort_key = "score";
    std::string order = "desc";
    int limit = LIMIT_DEFAULT;
};

struct JournalEntry {
    std::string kind;
    std::string sid;
    bool has_snapshot = false;
    Snippet snapshot;
};

// lexer.cpp
std::vector<std::string> lex_split(const std::string &line);
bool lex_word(const std::string &text);
bool lex_verb(const std::vector<std::string> &tokens, std::string &verb);
bool lex_pairs(const std::vector<std::string> &tokens, std::map<std::string, std::string> &fields);
bool lex_int(const std::string &text, i64 low, i64 high, i64 &out);
bool lex_keys(const std::map<std::string, std::string> &fields, const std::vector<std::string> &allowed,
              const std::vector<std::string> &required);

// domain.cpp
bool dom_is_id(const std::string &value);
bool dom_is_tag(const std::string &value);
bool dom_is_lang(const std::string &value);
bool dom_is_sort(const std::string &value);
bool dom_is_order(const std::string &value);
bool dom_tags(const std::string &raw, std::vector<std::string> &tags);
std::string dom_join(const std::vector<std::string> &tags);
Snippet dom_restore(const Snippet &snapshot);

// registry.cpp
class Registry {
  public:
    bool has(const std::string &sid) const;
    bool fetch(const std::string &sid, Snippet &out) const;
    int count() const;
    void put(const Snippet &snippet);
    bool remove(const std::string &sid);
    std::vector<Snippet> records() const;
    std::vector<std::pair<std::string, int>> lang_pairs() const;
    int lang_count(const std::string &lang) const;

  private:
    void release(const std::string &lang);
    std::unordered_map<std::string, Snippet> items_;
    std::map<std::string, int> langs_;
};

// journal.cpp
class JournalLog {
  public:
    void record(const std::string &kind, const std::string &sid, bool has_snapshot, const Snippet &snapshot);
    int depth() const;
    bool empty() const;
    bool pop(JournalEntry &out);

  private:
    std::deque<JournalEntry> entries_;
};

// search.cpp
bool srch_matches(const Snippet &snippet, const Query &query);
void srch_order(std::vector<Snippet> &rows, const std::string &sort_key, const std::string &order);
std::vector<std::string> srch_filter(std::vector<Snippet> rows, const Query &query);
std::vector<std::string> srch_leaderboard(std::vector<Snippet> rows, int top);

// metrics.cpp
struct Stats {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
};

Stats met_evaluate(const std::vector<i64> &scores);
std::vector<std::string> met_report(const Registry &store);

// ops.cpp
const std::vector<std::string> &ops_verbs();

class OperationEngine {
  public:
    Outcome dispatch(const std::string &verb, const std::map<std::string, std::string> &fields);
    int replay_depth() const;

  private:
    Outcome do_register(const std::map<std::string, std::string> &fields);
    Outcome do_update(const std::map<std::string, std::string> &fields);
    Outcome do_remove(const std::map<std::string, std::string> &fields);
    Outcome do_rollback(const std::map<std::string, std::string> &fields);
    Outcome do_filter(const std::map<std::string, std::string> &fields);
    Outcome do_leaderboard(const std::map<std::string, std::string> &fields);
    Outcome do_report(const std::map<std::string, std::string> &fields);

    Registry store_;
    JournalLog log_;
};

} // namespace engine

#endif
