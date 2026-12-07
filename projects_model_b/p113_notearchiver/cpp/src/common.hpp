#ifndef NOTEARCHIVER_COMMON_HPP
#define NOTEARCHIVER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

inline const std::string kActive = "ACTIVE";
inline const std::string kArchived = "ARCHIVED";
inline const i64 kMaxWords = 1000000;
inline const int kMaxTags = 8;
inline const int kMaxLimit = 500;
inline const int kMutationLimit = 1000;

struct Request {
    std::string verb;
    std::vector<std::pair<std::string, std::string>> pairs;

    bool has(const std::string &key) const;
    const std::string *find(const std::string &key) const;
};

struct Note {
    std::string nid;
    std::string book;
    std::string title;
    i64 words = 0;
    std::string status;
    std::vector<std::string> tags;
    i64 rev = 0;
};

struct Query {
    std::optional<std::string> book;
    std::optional<std::string> status;
    std::vector<std::string> tags;
    i64 min_words = 0;
    i64 max_words = kMaxWords;
    std::string sort = "id";
    std::string order = "asc";
    int limit = 50;
};

struct Stats {
    int count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
};

bool valid_ident(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
bool decode_int(const std::string &text, i64 low, i64 high, i64 &out);
bool decode_tags(const std::string &text, std::vector<std::string> &out);
bool parse_line(const std::string &line, Request &request, std::string &error);

Note make_note(const std::string &nid, const std::string &book, const std::string &title,
               i64 words, const std::vector<std::string> &tags);
Note clone_note(const Note &note);
std::string tag_text(const Note &note);
std::string note_line(const Note &note);
bool status_of(const std::string &text, std::string &out);

class Registry {
public:
    bool add(const Note &note);
    void put(const Note &note);
    bool drop(const std::string &nid);
    Note *get(const std::string &nid);
    const Note *find(const std::string &nid) const;
    bool has(const std::string &nid) const;
    std::vector<Note> all_notes() const;
    int size() const;
    int count_status(const std::string &status) const;
    int book_size(const std::string &book) const;

private:
    std::unordered_map<std::string, Note> notes_;
    std::vector<std::string> order_;
    std::unordered_map<std::string, int> books_;
};

class Journal {
public:
    void record(const Note *before, const Note &after);
    int size() const;
    int undo(int count, Registry &registry);

private:
    struct Entry {
        bool had_before = false;
        Note before;
        std::string nid;
    };
    std::deque<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> register_note(const Request &request);
    std::vector<std::string> update(const Request &request);
    std::vector<std::string> archive(const Request &request);
    std::vector<std::string> restore(const Request &request);
    std::vector<std::string> rollback(const Request &request);

private:
    std::vector<std::string> transition(const Request &request, const std::string &target,
                                        const std::string &verb);
    Registry &registry_;
    Journal &journal_;
};

bool matches(const Note &note, const Query &query);
std::vector<Note> scan(const std::vector<Note> &notes, const Query &query);
void order_notes(std::vector<Note> &notes, const std::string &sort_key, bool descending);
std::vector<Note> rank_notes(const std::vector<Note> &notes, int count);

i64 mean_of(const std::vector<i64> &values);
i64 median_of(const std::vector<i64> &values);
i64 percentile_of(const std::vector<i64> &values, int pct);
Stats summarize(const std::vector<Note> &notes);
std::string header(const std::string &label,
                   const std::vector<std::pair<std::string, i64>> &pairs);

int run_cli(std::istream &in);

}  // namespace engine

#endif
