#ifndef P460_COMMON_HPP
#define P460_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty };

static constexpr int MAX_DATASETS = 64;
static constexpr int MAX_COLS = 8;
static constexpr int MAX_ROWS = 200;
static constexpr i64 INT_MIN_VALUE = -1000000000;
static constexpr i64 INT_MAX_VALUE = 1000000000;

struct Column {
    std::string name;
    std::string kind;
};

struct Dataset {
    std::string id;
    std::string format;
    std::vector<Column> cols;
    std::vector<std::vector<std::string>> rows;
    const Column *column(const std::string &name) const;
};

struct Registry {
    std::unordered_map<std::string, Dataset> items;
    Dataset *get(const std::string &id);
    const Dataset *get(const std::string &id) const;
    bool add(Dataset dataset);
    bool remove(const std::string &id);
    int count() const;
};

struct Journal {
    struct Entry {
        std::string kind;
        std::string id;
    };
    std::vector<Entry> entries;
    void record(const std::string &kind, const std::string &id);
    bool empty() const;
    int rollback(Registry &registry, int steps);
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::string define(const std::string &idText, const std::string &formatText,
                       const std::string &schemaText);
    std::string append(const std::string &idText, const std::string &valuesText);
    std::string convert(const std::string &sourceText, const std::string &newText,
                        const std::string &formatText, const std::string &specsText);
    Registry &registry_ref();

private:
    Registry &registry_;
    Journal &journal_;
};

struct QueryResult {
    std::string summary;
    std::vector<std::string> rows;
};

std::vector<std::string> tokenize(const std::string &line);
std::vector<std::string> splitList(const std::string &text);
std::string toLower(const std::string &text);
bool parseIntToken(const std::string &text, i64 &value,
                   i64 low = INT_MIN_VALUE, i64 high = INT_MAX_VALUE);
std::string parseIdent(const std::string &text, int maxLen = 16);
std::string parseName(const std::string &text, int maxLen = 16);
std::string parseFormat(const std::string &text);
std::string parseType(const std::string &text);
bool validString(const std::string &text);
std::string parseBool(const std::string &text);
i64 truncDiv(i64 total, i64 count);

bool parseSchema(const std::string &text, std::vector<Column> &columns);
std::string canonicalCell(const std::string &token, const std::string &kind);
std::string convertCell(const std::string &cell, const std::string &sourceKind,
                        const std::string &targetKind);

QueryResult filterRows(Registry &registry, const std::string &id,
                       const std::string &columnName, const std::string &op,
                       const std::string &text);
QueryResult rankRows(Registry &registry, const std::string &id,
                     const std::string &columnName, const std::string &kText);
std::string reportColumn(Registry &registry, const std::string &id,
                         const std::string &columnName);
}

#endif
