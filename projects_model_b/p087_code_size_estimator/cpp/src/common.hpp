#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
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

constexpr i64 MAX_FIELD = 1000000;
constexpr std::size_t MODULE_CAPACITY = 512;
constexpr std::size_t JOURNAL_CAPACITY = 4096;

enum class Status { Ok, BadArg, NotFound, Empty, Exists, Full, Syntax, Range, Command };
enum class SizeClass { Empty, Small, Medium, Large };

struct Module {
    std::string id;
    std::string lang;
    i64 loc = 0;
    i64 comments = 0;
    i64 blanks = 0;
    i64 deps = 0;

    i64 total() const;
    i64 density() const;
    SizeClass size() const;
};

struct Snapshot {
    bool present = false;
    Module value;
};

bool splitPair(const std::string &token, std::string &key, std::string &value);
bool decodeInt(const std::string &raw, i64 &value);
bool decodeBounded(const std::string &raw, i64 low, i64 high, i64 &value);
bool validId(const std::string &raw);
bool validKey(const std::string &key);

std::vector<std::string> tokenize(const std::string &line);
const std::vector<std::string> &languages();
bool normalizeLang(const std::string &raw, std::string &lang);
const char *sizeName(SizeClass status);
bool makeModule(const std::string &id, const std::string &lang, i64 loc,
                i64 comments, i64 blanks, i64 deps, Module &module);

class Registry {
public:
    std::size_t count() const;
    bool has(const std::string &id) const;
    const Module *find(const std::string &id) const;
    bool add(const Module &module);
    void put(const Module &module);
    bool remove(const std::string &id);
    Snapshot snapshot(const std::string &id) const;
    void restore(const std::string &id, const Snapshot &before);
    std::vector<Module> list() const;

private:
    std::unordered_map<std::string, Module> items_;
    std::size_t mutations_ = 0;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t limit = JOURNAL_CAPACITY);
    void record(const std::string &id, const Snapshot &before);
    std::size_t depth() const;
    std::size_t rollback(Registry &registry, std::size_t steps);
    void clear();

private:
    struct Entry {
        std::string id;
        Snapshot before;
    };
    std::deque<Entry> entries_;
    std::size_t limit_;
};

class OperationEngine {
public:
    Status registerModule(const Module &module, std::string &line);
    Status updateModule(const std::string &id, const std::string &field,
                        i64 value, std::string &line);
    Status removeModule(const std::string &id, std::string &line);
    Status rollback(std::size_t steps, std::string &line);
    const Registry &registry() const;
    const JournalLog &journal() const;

private:
    Registry registry_;
    JournalLog journal_;
};

enum class SortKey { Loc, Total, Density, Deps, Id };

bool parseSortKey(const std::string &raw, SortKey &key);
bool parseDescending(const std::string &raw, bool &descending);

struct Query {
    std::string lang;
    i64 min_loc = 0;
    i64 max_loc = MAX_FIELD;
    i64 limit = 5;
    SortKey sort = SortKey::Loc;
    bool descending = true;
};

std::size_t selectModules(const std::vector<Module> &input, const Query &query,
                          std::vector<Module> &shown);
std::string formatRow(const Module &module);
std::vector<std::string> reportLines(const std::vector<Module> &modules);
} // namespace engine
