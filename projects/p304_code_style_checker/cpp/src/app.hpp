#include <algorithm>
#include <cerrno>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace app {

struct CodeState {
    std::string lang;
    int loc;
    int indent;
    int depth;
    int docs;
    int unused;
};

struct CodeFile {
    std::string file_id;
    std::string lang;
    int loc;
    int indent;
    int depth;
    int docs;
    int unused;
    CodeFile();
    CodeFile(const std::string &id, const std::string &language, int lines, int indent_size,
             int max_depth, int doc_pct, int unused_count);
    CodeState snapshot() const;
    void restore(const CodeState &state);
    CodeFile copy() const;
};

struct Store {
    int capacity;
    std::map<std::string, CodeFile> records;
    explicit Store(int cap = 1000);
    int count() const;
    bool contains(const std::string &file_id) const;
    CodeFile *get(const std::string &file_id);
    bool add(const CodeFile &record);
    bool remove(const std::string &file_id);
    bool restore(const CodeFile &record);
    std::vector<std::string> identifiers() const;
    std::vector<CodeFile> values() const;
};

struct HistoryEntry {
    std::string action;
    std::string file_id;
    CodeFile before;
    bool has_before;
    HistoryEntry();
};

struct History {
    std::size_t limit;
    std::vector<HistoryEntry> entries;
    explicit History(std::size_t cap = 512);
    void record(const std::string &action, const std::string &file_id, const CodeFile *before);
    bool pop(HistoryEntry &entry);
    std::size_t depth() const;
    bool is_empty() const;
};

struct Evaluation {
    int score;
    std::string grade;
    int issues;
};

struct RankRow {
    std::string file_id;
    int score;
    std::string grade;
    int issues;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, int low, int high, int &value);
bool valid_id(const std::string &text);
std::string parse_lang(const std::string &text);
std::string parse_lang_filter(const std::string &text);

std::string add_file(Store &store, History &history, const std::vector<std::string> &args);
std::string update_file(Store &store, History &history, const std::vector<std::string> &args);
std::string delete_file(Store &store, History &history, const std::vector<std::string> &args);
std::string undo_last(Store &store, History &history);

bool matches_language(const CodeFile &record, const std::string &lang_filter);
std::vector<CodeFile> select_records(const Store &store, const std::string &lang_filter);
std::map<std::string, int> count_by_language(const Store &store);

Evaluation evaluate(const CodeFile &record);
std::string statistics(const Store &store, const std::string &lang_filter);

std::vector<RankRow> ranked(const Store &store, const std::string &lang_filter, int min_score);
std::vector<std::string> rank_lines(const Store &store, const std::string &lang_filter, int limit, int min_score);

std::vector<std::string> dispatch(Store &store, History &history, const std::vector<std::string> &tokens);

}  // namespace app
