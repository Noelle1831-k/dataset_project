#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok, BadSyntax, BadArg, BadId, BadKind, BadFormat, BadValue, BadField,
    Duplicate, NotFound, Empty
};
std::string statusText(Status status);

struct Record {
    std::string id, kind, src, dst, status;
    i64 size = 0, priority = 0, score = 0, attempts = 0;
};

namespace lex {
std::vector<std::string> tokenize(const std::string& line);
bool decodeInt(const std::string& token, i64 low, i64 high, i64& value);
bool decodeId(const std::string& token, std::string& value);
bool decodeWord(const std::string& token, const std::vector<std::string>& allowed,
                std::string& value);
bool splitAssignment(const std::string& token, std::string& key, std::string& value);
}

namespace dom {
bool kindExists(const std::string& kind);
const std::vector<std::string>& allKinds();
const std::vector<std::string>& formatsFor(const std::string& kind);
const std::vector<std::string>& allFormats();
bool statusValid(const std::string& status);
bool profileValid(const std::string& profile);
i64 computeScore(const std::string& kind, i64 size, const std::string& profile);
Record buildRecord(const std::string& id, const std::string& kind, const std::string& src,
                   const std::string& dst, i64 size, i64 priority);
}

class Registry {
public:
    std::map<std::string, Record> records;
    bool add(const Record& record);
    const Record* find(const std::string& id) const;
    Record* find(const std::string& id);
    bool remove(const std::string& id);
    std::size_t count() const;
    std::vector<Record> snapshot() const;
    void restore(const std::vector<Record>& saved);
    std::vector<Record> all() const;
    i64 statusCount(const std::string& status) const;
    std::map<std::string, i64> kindCounts() const;
};

class JournalLog {
public:
    static const std::size_t LIMIT = 50;
    std::vector<std::vector<Record>> history;
    void capture(const std::vector<Record>& snapshot);
    std::size_t depth() const;
    bool canRollback(i64 steps) const;
    bool rollback(Registry& registry, i64 steps);
};

class OperationEngine {
public:
    explicit OperationEngine(Registry& registry) : registry_(registry) {}
    Status registerJob(const std::vector<std::string>& args, Record& output);
    Status update(const std::vector<std::string>& args, std::string& id, i64& changes);
    Status remove(const std::vector<std::string>& args, std::string& id);
    Status convert(const std::vector<std::string>& args, std::string& id, i64& score);
private:
    Registry& registry_;
};

struct Query {
    bool hasKind = false, hasSrc = false, hasDst = false, hasStatus = false;
    bool hasMinSize = false, hasMaxSize = false, hasMinScore = false;
    std::string kind, src, dst, status, sortKey = "id", order = "asc";
    i64 minSize = 0, maxSize = 0, minScore = 0, top = 100;
};

class SearchService {
public:
    explicit SearchService(const Registry& registry) : registry_(registry) {}
    Status run(const std::vector<std::string>& args, std::vector<Record>& selected,
               i64& count) const;
private:
    Status parse(const std::vector<std::string>& args, Query& query) const;
    static bool matches(const Record& record, const Query& query);
    const Registry& registry_;
};

namespace met {
i64 median(std::vector<i64> values);
i64 percentile(std::vector<i64> values, i64 percent);
std::string renderRecord(const Record& record);
std::string renderMetrics(const Registry& registry, std::size_t journalDepth);
}
}
