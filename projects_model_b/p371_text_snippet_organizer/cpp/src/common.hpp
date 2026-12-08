#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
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
constexpr int MAX_RECORDS = 512;
constexpr int MAX_ID_LEN = 16;
constexpr int MAX_TITLE = 80;
constexpr int MAX_BODY = 80;
constexpr int MAX_DESC = 120;
constexpr int MAX_TAGS = 8;
constexpr int MAX_TAG_LEN = 12;
constexpr int JOURNAL_LIMIT = 256;

enum class Status { Ok, Syntax, BadArg, NotFound, Empty, Exists, Full };

struct CommandError {
    Status status;
    explicit CommandError(Status value) : status(value) {}
};

const char *status_text(Status status);

struct ParsedLine {
    std::string command;
    std::unordered_map<std::string, std::string> args;
};

ParsedLine parse_line(const std::string &line);
i64 parse_int(const std::unordered_map<std::string, std::string> &args,
              const std::string &key, i64 fallback, i64 low, i64 high);
bool has_key(const std::unordered_map<std::string, std::string> &args,
             const std::string &key);
void require_keys(const std::unordered_map<std::string, std::string> &args,
                  const std::vector<std::string> &required,
                  const std::vector<std::string> &optional = {});
std::string token_text(const std::string &value, int low, int high);

struct Snippet {
    std::string id;
    std::string title;
    std::string body;
    std::string desc;
    std::vector<std::string> tags;
    int rev = 0;
    i64 seq = 0;
    i64 score = 0;

    Snippet() = default;
    void refresh();
    std::string tags_text() const;
};

std::string validate_id(const std::string &value);
std::vector<std::string> normalize_tags(const std::string &raw);
i64 score_for(const std::string &title, const std::string &body,
              const std::string &desc, const std::vector<std::string> &tags);
Snippet build_snippet(const std::string &id, const std::string &title,
                      const std::string &body, const std::string &desc,
                      const std::vector<std::string> &tags, i64 seq);

class Registry {
  private:
    std::unordered_map<std::string, Snippet> items_;
    i64 last_seq_ = 0;

  public:
    i64 next_seq();
    bool exists(const std::string &id) const;
    const Snippet &get(const std::string &id) const;
    void add(const Snippet &item);
    void replace(const Snippet &item);
    Snippet remove(const std::string &id);
    void restore(const Snippet &item);
    std::vector<Snippet> all_items() const;
    std::size_t counts() const;
};

enum class JournalKind { Register, Update, Remove };

struct JournalEntry {
    JournalKind kind;
    Snippet old;
};

class JournalLog {
  private:
    std::deque<JournalEntry> entries_;
    std::size_t limit_;

  public:
    explicit JournalLog(std::size_t limit = JOURNAL_LIMIT);
    void record(JournalKind kind, const Snippet &snapshot);
    std::size_t size() const;
    bool can_rollback(int steps) const;
    int rollback(Registry &registry, int steps);
};

class OperationEngine {
  private:
    Registry *registry_;
    JournalLog *journal_;

  public:
    OperationEngine(Registry *registry, JournalLog *journal);
    std::vector<std::string> register_snippet(
        const std::unordered_map<std::string, std::string> &args);
    std::vector<std::string> update_snippet(
        const std::unordered_map<std::string, std::string> &args);
    std::vector<std::string> remove_snippet(
        const std::unordered_map<std::string, std::string> &args);
    std::vector<std::string> rollback_snippet(
        const std::unordered_map<std::string, std::string> &args);
    std::vector<std::string> search_snippets(
        const std::unordered_map<std::string, std::string> &args);
    std::vector<std::string> report_snippets(
        const std::unordered_map<std::string, std::string> &args);
    std::vector<std::string> inspect_snippet(
        const std::unordered_map<std::string, std::string> &args);
};

std::vector<std::string> run_search(
    const std::vector<Snippet> &items,
    const std::unordered_map<std::string, std::string> &args);
std::vector<std::string> build_report(
    const std::vector<Snippet> &items,
    const std::unordered_map<std::string, std::string> &args);

} // namespace engine
