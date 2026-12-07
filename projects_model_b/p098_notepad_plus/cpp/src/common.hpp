#ifndef P098_COMMON_HPP
#define P098_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class Lifecycle { Active, Archived };

struct Args {
    std::map<std::string, std::string> values;
};

struct ParsedLine {
    bool ok = false;
    std::string verb;
    Args args;
    std::string code;
};

struct Document {
    std::string id;
    std::string title;
    std::string theme;
    Lifecycle status = Lifecycle::Active;
    std::string text;
    i64 revision = 0;
};

struct Snapshot {
    std::string text;
    i64 revision;
    Lifecycle status;
    std::string action;
};

struct OpResult {
    bool ok = false;
    std::vector<std::string> lines;
    std::string code;
};

inline OpResult ok_result(std::vector<std::string> lines) {
    return OpResult{true, std::move(lines), ""};
}

inline OpResult err_result(const std::string &code) {
    return OpResult{false, {}, code};
}

ParsedLine lex_parse_line(const std::string &line);
bool lex_parse_int(const std::string &value, i64 low, i64 high, i64 &out);
bool lex_clean_keys(const Args &args, std::initializer_list<const char *> allowed);
bool lex_require(const Args &args, std::initializer_list<const char *> names);
const std::string *lex_get(const Args &args, const std::string &key);
std::string lex_decode(const std::string &raw);
bool lex_text_ok(const std::string &raw);
bool lex_theme_ok(const std::string &value);
bool lex_status_ok(const std::string &value);
bool lex_id_ok(const std::string &value);
bool lex_title_ok(const std::string &value);

Document dom_make(const std::string &id, const std::string &title,
                  const std::string &theme, Lifecycle status,
                  const std::string &text);
i64 dom_chars(const Document &doc);
i64 dom_words(const Document &doc);
i64 dom_lines(const Document &doc);
i64 dom_score(const Document &doc);
const char *dom_life_name(Lifecycle status);
Lifecycle dom_life_from(const std::string &value);
std::string dom_canonical(const Document &doc);

class Registry {
public:
    bool add(const Document &doc);
    Document *get(const std::string &id);
    const Document *get(const std::string &id) const;
    bool remove(const std::string &id);
    std::vector<Document> ordered() const;
    i64 size() const;
    i64 active_count() const;
    i64 archived_count() const;
private:
    std::unordered_map<std::string, Document> docs_;
};

class JournalLog {
public:
    void record(const Document &doc, const std::string &action);
    i64 history(const std::string &id) const;
    i64 undo(Document &doc, i64 steps);
    void discard(const std::string &id);
private:
    std::unordered_map<std::string, std::vector<Snapshot>> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    OpResult create(const Args &args);
    OpResult edit(const Args &args);
    OpResult undo(const Args &args);
    OpResult remove(const Args &args);
private:
    Registry &registry_;
    JournalLog &journal_;
};

OpResult srch_search(const std::vector<Document> &docs, const Args &args);
OpResult srch_leaderboard(const std::vector<Document> &docs, const Args &args);
std::vector<std::string> met_global(const Registry &registry);
std::vector<std::string> met_document(const Document &doc, const JournalLog &journal);
OpResult met_report(const Registry &registry, const JournalLog &journal, const Args &args);

}  // namespace engine

#endif
