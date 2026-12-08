#ifndef PASSWORD_ENGINE_COMMON_HPP
#define PASSWORD_ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, Syntax, BadArg, Range, NotFound, Duplicate, Rollback, Empty, Command };

inline const char* statusCode(Status status) {
    switch (status) {
        case Status::Syntax: return "E_SYNTAX";
        case Status::BadArg: return "E_ARG";
        case Status::Range: return "E_RANGE";
        case Status::NotFound: return "E_NOT_FOUND";
        case Status::Duplicate: return "E_DUPLICATE";
        case Status::Rollback: return "E_ROLLBACK";
        case Status::Empty: return "E_EMPTY";
        case Status::Command: return "E_CMD";
        case Status::Ok: break;
    }
    return "E_STATE";
}

struct ProtocolError {
    std::string code;
    Status status;
    std::string message;
};

[[noreturn]] inline void fail(Status status, const std::string& message) {
    throw ProtocolError{statusCode(status), status, message};
}

struct ParsedLine {
    std::string verb;
    std::map<std::string, std::string> values;
};

ParsedLine tokenize(const std::string& line);
int parseInteger(const std::map<std::string, std::string>& values,
                 const std::string& key, int low, int high, bool required,
                 int defaultValue = 0);
int parseBool(const std::map<std::string, std::string>& values,
              const std::string& key, bool required, int defaultValue = 0);
std::string parseId(const std::map<std::string, std::string>& values,
                    const std::string& key, bool required);
void rejectUnknown(const std::map<std::string, std::string>& values,
                   const std::vector<std::string>& allowed);

struct Recipe {
    std::string rid;
    int length = 0;
    int upper = 0;
    int lower = 0;
    int digits = 0;
    int symbols = 0;
    int ambiguous = 0;
    i64 seed = 0;
    int version = 1;
    bool generated = false;
    std::string password;
    int score = 0;
    int entropy = 0;
};

int classCount(const Recipe& recipe);
std::vector<std::pair<std::string, std::string>> enabledPools(const Recipe& recipe);
std::string cleanAlphabet(const std::string& text, int ambiguous);
int poolSize(const Recipe& recipe);
int ilog2(int value);
Recipe cloneRecipe(const Recipe& recipe);
int signedScore(const Recipe& recipe);
void invalidate(Recipe& recipe);
void validatePolicy(int length, int upper, int lower, int digits, int symbols);
Recipe buildRecipe(const std::map<std::string, std::string>& values);

class Registry {
public:
    bool exists(const std::string& rid) const;
    Recipe* get(const std::string& rid);
    const Recipe* get(const std::string& rid) const;
    void put(const Recipe& recipe);
    void add(const Recipe& recipe);
    bool remove(const std::string& rid);
    void removeAny(const std::string& rid);
    std::vector<Recipe> allRecipes() const;
    std::size_t size() const;
    int generatedCount() const;
    int totalVersion() const;
    int revision() const;
    void setRevision(int value);

private:
    std::unordered_map<std::string, Recipe> items_;
    int revision_ = 0;
};

struct JournalEntry {
    std::string kind;
    std::string rid;
    bool hasBefore = false;
    Recipe before;
    int revisionBefore = 0;
};

class JournalLog {
public:
    void record(const std::string& kind, const std::string& rid,
                const Recipe* before, int revisionBefore);
    std::size_t depth() const;
    bool canRollback(int steps) const;
    JournalEntry pop();
    std::optional<std::string> peekKind() const;
    void clear();
    std::vector<std::string> kinds() const;

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& log);
    std::vector<std::string> create(const std::map<std::string, std::string>& values);
    std::vector<std::string> update(const std::map<std::string, std::string>& values);
    std::vector<std::string> remove(const std::map<std::string, std::string>& values);
    std::vector<std::string> generate(const std::map<std::string, std::string>& values);

private:
    int commit(const std::string& kind, const Recipe& recipe, const Recipe* before);
    Registry& registry_;
    JournalLog& log_;
};

std::string materialize(const Recipe& recipe);
std::uint32_t xorshift32(std::uint32_t state);

std::vector<Recipe> filterRecipes(const Registry& registry,
                                  const std::map<std::string, std::string>& values);
std::vector<Recipe> rankRecipes(const Registry& registry, int limit);
std::vector<std::string> scanIds(const Registry& registry, const std::string& prefix);

int meanLength(const std::vector<Recipe>& recipes);
int medianLength(const std::vector<Recipe>& recipes);
int maxScore(const std::vector<Recipe>& recipes);
int outlierCount(const std::vector<Recipe>& recipes);
std::vector<std::string> renderFilter(const std::vector<Recipe>& recipes);
std::vector<std::string> renderRank(const std::vector<Recipe>& ordered, int total);

std::vector<std::string> rollback(Registry& registry, JournalLog& log,
                                  const std::map<std::string, std::string>& values);
bool dispatch(const std::string& line, Registry& registry, JournalLog& log,
              OperationEngine& engine, std::vector<std::string>& output);

}  // namespace engine

#endif
