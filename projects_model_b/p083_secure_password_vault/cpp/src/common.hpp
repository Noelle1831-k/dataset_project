#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Entry {
    std::string ident, vault, service, secret, grade;
    i64 strength = 0;
    i64 version = 1;
};

struct Analysis {
    i64 length = 0, classes = 0, unique = 0, repeats = 0, common = 0, strength = 0;
    std::string grade;
};

struct ParseResult {
    bool ok = false;
    std::string command;
    std::map<std::string, std::string> args;
};

bool validId(const std::string& value);
bool validVault(const std::string& value);
bool validService(const std::string& value);
bool validSecret(const std::string& value);
bool parseBounded(const std::string& text, i64 low, i64 high, i64& out);
ParseResult parseLine(const std::string& line);

std::string gradeFor(i64 score);
bool gradeValid(const std::string& value);
Analysis analyzeSecret(const std::string& secret);
Entry makeEntry(const std::string& ident, const std::string& vault,
                const std::string& service, const std::string& secret, i64 version);

struct Registry {
    std::unordered_map<std::string, Entry> entries;
    i64 revision = 0;
    void add(const Entry& entry);
    Entry* get(const std::string& ident);
    bool contains(const std::string& ident) const;
    void drop(const std::string& ident);
    void replace(const Entry& entry);
    void restore(const Entry& entry);
    i64 bump();
    std::vector<Entry> allEntries() const;
    int vaultCount() const;
};

struct Journal {
    struct Record { int kind; Entry saved; };
    std::deque<Record> records;
    void noteRegister(const Entry& entry);
    void noteUpdate(const Entry& before);
    void noteRemove(const Entry& before);
    int size() const;
    bool empty() const;
    int rollback(Registry& registry, i64 steps);
};

bool ensureKeys(const std::map<std::string, std::string>& args,
                const std::vector<std::string>& required,
                const std::vector<std::string>& optional, std::string& err);
bool opRegister(Registry&, Journal&, const std::map<std::string, std::string>&,
                std::vector<std::string>&, std::string&);
bool opUpdate(Registry&, Journal&, const std::map<std::string, std::string>&,
              std::vector<std::string>&, std::string&);
bool opRemove(Registry&, Journal&, const std::map<std::string, std::string>&,
              std::vector<std::string>&, std::string&);
bool opAnalyze(Registry&, const std::map<std::string, std::string>&,
               std::vector<std::string>&, std::string&);
bool opRollback(Registry&, Journal&, const std::map<std::string, std::string>&,
                std::vector<std::string>&, std::string&);

std::vector<Entry> selectEntries(const std::vector<Entry>& source,
    const std::string& vault, i64 minimum, const std::string& grade,
    const std::string& order, i64 limit);
std::vector<Entry> topEntries(const std::vector<Entry>& source, i64 count);
std::string entryLine(const Entry& entry);
std::vector<std::string> renderFilter(const std::vector<Entry>& source,
    const std::string& vault, i64 minimum, const std::string& grade,
    const std::string& order, i64 limit);

i64 percentile90(const std::vector<i64>& scores);
std::vector<std::string> renderReport(const std::vector<Entry>& source, int vaultCount, i64 top);
} // namespace engine
