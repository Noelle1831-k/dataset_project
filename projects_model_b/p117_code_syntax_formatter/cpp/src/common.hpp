#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
inline constexpr int kMaxHistory = 64;
inline constexpr int kMaxCode = 160;
inline constexpr int kMaxId = 16;

struct Document {
    std::string ident;
    std::string lang;
    int indent = 2;
    std::string code;
    int revision = 1;
    std::string status = "RAW";
    int score = 0;
    int lines = 0;
    int depth = 0;
    std::string grade = "RAW";
};

struct FormatResult {
    std::vector<std::string> lines;
    int depth = 0;
    int score = 0;
};

struct GradeStats {
    int count = 0;
    int mean = 0;
    int median = 0;
    int maximum = 0;
    int high = 0;
};

struct CommandResult {
    std::vector<std::string> lines;
    bool stop = false;
};

struct EngineError {
    std::string code;
    explicit EngineError(std::string value) : code(std::move(value)) {}
};

using Params = std::unordered_map<std::string, std::string>;

Params parse_line(const std::string& line, std::string& command);
void require_keys(const Params& params, std::initializer_list<const char*> allowed,
                  std::initializer_list<const char*> required = {});
int parse_integer(const std::string& value, int minimum, int maximum);
std::string parse_id(const std::string& value);
std::string parse_lang(const std::string& value);
std::string parse_code(const std::string& value);
int parse_steps(const std::string& value);

Document clone_document(const Document& document);
Document build_document(const std::string& ident, const std::string& lang,
                        int indent, const std::string& code);
Document update_document(Document document, const std::optional<std::string>& code,
                         const std::optional<int>& indent);
std::string classify(int score);
void validate_document(const Document& document);

class Registry {
public:
    Document add(Document document);
    Document put(Document document);
    Document& get(const std::string& ident);
    const Document* find(const std::string& ident) const;
    bool exists(const std::string& ident) const;
    Document remove(const std::string& ident);
    std::vector<Document> all() const;
    int size() const;
private:
    std::unordered_map<std::string, Document> documents_;
    std::unordered_map<std::string, int> language_counts_{
        {"py", 0}, {"js", 0}, {"cpp", 0}, {"c", 0}};
};

class JournalLog {
public:
    int record(const Document& document);
    Document rewind(const std::string& ident, int steps);
    int depth(const std::string& ident) const;
    void forget(const std::string& ident);
private:
    std::unordered_map<std::string, std::deque<Document>> history_;
};

std::vector<Document> select_documents(const std::vector<Document>& documents,
                                       const std::optional<std::string>& lang,
                                       const std::optional<std::string>& grade);
std::vector<Document> rank_documents(std::vector<Document> documents);
std::vector<Document> take_top(std::vector<Document> documents, int limit);

std::string normalize_source(const std::string& text);
FormatResult format_source(const std::string& code, int indent_width);
GradeStats summarize(const std::vector<Document>& documents);
std::vector<std::string> render_format(const Document& document,
                                       const std::vector<std::string>& rendered);
std::vector<std::string> render_leaderboard(const std::vector<Document>& documents,
                                            const GradeStats& stats);

class OperationEngine {
public:
    Document register_document(const std::string& ident, const std::string& lang,
                               int indent, const std::string& code);
    Document update(const std::string& ident, const std::optional<std::string>& code,
                    const std::optional<int>& indent);
    std::pair<Document, std::vector<std::string>> format_document(const std::string& ident);
    Document remove(const std::string& ident);
    std::pair<Document, int> rollback(const std::string& ident, int steps);
    std::vector<std::string> leaderboard(int limit, const std::optional<std::string>& lang,
                                         const std::optional<std::string>& grade);
private:
    Document required(const std::string& ident);
    Registry registry_;
    JournalLog journal_;
};
} // namespace engine
