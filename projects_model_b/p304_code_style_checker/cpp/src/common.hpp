#ifndef P304_COMMON_HPP
#define P304_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct DecodedInt {
    i64 value = 0;
    std::string error;
};

struct DecodedText {
    std::string value;
    std::string error;
};

struct Pair {
    std::string key;
    std::string value;
};

struct PairResult {
    std::vector<Pair> pairs;
    std::string error;
};

struct FileRecord {
    std::string file_id;
    std::string path;
    std::string lang;
    i64 lines = 1;
    i64 indent = 0;
    i64 naming = 0;
    i64 unused = 0;
    i64 docs = 0;
    i64 score = -1;
    std::string grade = "-";
    std::string status = "PENDING";
    i64 audits = 0;
};

struct RegistryState {
    std::vector<std::string> order;
    std::vector<FileRecord> items;
};

struct JournalFrame {
    std::string label;
    RegistryState state;
};

struct FilterSpec {
    std::string sort = "id";
    std::string order = "ASC";
    i64 limit = 1000;
    i64 min_score = -1;
    i64 max_score = 10000;
    bool has_id = false;
    bool has_path = false;
    bool has_lang = false;
    bool has_grade = false;
    bool has_status = false;
    std::string id;
    std::string path;
    std::string lang;
    std::string grade;
    std::string status;
};

struct MetricsSummary {
    i64 files = 0;
    i64 audited = 0;
    i64 clean = 0;
    i64 review = 0;
    i64 block = 0;
    i64 pending = 0;
    i64 avg = 0;
    i64 median = 0;
    i64 min = 0;
    i64 max = 0;
};

std::vector<std::string> lex_tokenize(const std::string &line);
DecodedInt lex_decode_int(const std::string &token, i64 low, i64 high);
DecodedText lex_decode_id(const std::string &token);
DecodedText lex_decode_lang(const std::string &token);
DecodedText lex_decode_path(const std::string &token);
PairResult lex_parse_pairs(const std::vector<std::string> &tokens);
bool lex_pair_has(const PairResult &parsed, const std::string &key);
std::string lex_pair_get(const PairResult &parsed, const std::string &key);

FileRecord dom_make_record(const std::string &id, const std::string &path,
                           const std::string &lang, i64 lines);
FileRecord dom_clone(const FileRecord &record);
std::string dom_grade_for(i64 score);
std::string dom_status_for(i64 score, i64 indent, i64 naming, i64 unused, i64 docs);
void dom_apply_audit(FileRecord &record, const std::vector<i64> &counts);

class Registry {
public:
    void add(const FileRecord &record);
    FileRecord *get(const std::string &fileId);
    const FileRecord *get(const std::string &fileId) const;
    bool remove(const std::string &fileId);
    std::vector<FileRecord> records() const;
    i64 count() const;
    std::vector<FileRecord> audited() const;
    RegistryState capture() const;
    void restore(const RegistryState &state);

private:
    std::unordered_map<std::string, FileRecord> items_;
    std::vector<std::string> order_;
};

class JournalLog {
public:
    std::string capture(RegistryState state);
    const RegistryState *restore(const std::string &label) const;
    i64 size() const;
    std::vector<std::string> labels() const;

private:
    std::deque<JournalFrame> frames_;
    i64 next_ = 1;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::vector<std::string> register_file(const std::vector<std::string> &tokens);
    std::vector<std::string> audit_file(const std::vector<std::string> &tokens);
    std::vector<std::string> remove_file(const std::vector<std::string> &tokens);
    std::vector<std::string> rollback(const std::vector<std::string> &tokens);

private:
    std::string checkpoint();
    Registry &registry_;
    JournalLog &journal_;
};

FilterSpec srch_parse_filter(const std::vector<std::string> &tokens, std::string &error);
std::vector<std::string> srch_filter(const Registry &registry,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> srch_leaderboard(const Registry &registry,
                                          const std::vector<std::string> &tokens);

class MetricsCalculator {
public:
    MetricsSummary summarize(const std::vector<FileRecord> &records) const;
};

std::vector<std::string> met_report(const Registry &registry,
                                    const std::vector<std::string> &tokens,
                                    const MetricsCalculator &calculator);

}  // namespace engine

#endif
