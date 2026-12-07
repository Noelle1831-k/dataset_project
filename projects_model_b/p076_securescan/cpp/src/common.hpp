#ifndef SECURESCAN_COMMON_HPP
#define SECURESCAN_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class JournalKind { Register, Update, Remove };

constexpr i64 kMaxSize = 1048576;
constexpr i64 kMaxRisk = 1000;
constexpr i64 kQuarantineRisk = 600;

struct Entity {
    std::string scanId;
    std::string target;
    std::string category;
    std::string status;
    i64 risk = 0;
    i64 sizeKb = 0;
};

struct JournalEntry {
    JournalKind kind = JournalKind::Register;
    std::string scanId;
    i64 prevRisk = 0;
    std::string prevStatus;
    Entity snapshot;
};

struct Result {
    bool ok = true;
    bool stop = false;
    std::string err;
    std::vector<std::string> lines;
};

inline Result resErr(const char *code) {
    Result out;
    out.ok = false;
    out.err = code;
    return out;
}

inline Result resErr(const std::string &code) {
    Result out;
    out.ok = false;
    out.err = code;
    return out;
}

inline Result resLine(const std::string &line) {
    Result out;
    out.lines.push_back(line);
    return out;
}

class Registry {
public:
    bool add(const Entity &entity);
    bool replace(const Entity &entity);
    bool remove(const std::string &scanId, Entity &out);
    bool get(const std::string &scanId, Entity &out) const;
    bool exists(const std::string &scanId) const;
    std::vector<Entity> all() const;
    i64 count() const;
    void counts(i64 &total, i64 &open, i64 &quarantined, i64 &critical) const;

private:
    void bump(const Entity &entity, int delta);
    std::map<std::string, Entity> items_;
    i64 total_ = 0;
    i64 open_ = 0;
    i64 quarantined_ = 0;
    i64 critical_ = 0;
};

class Journal {
public:
    i64 depth() const;
    void recordRegister(const std::string &scanId);
    void recordUpdate(const std::string &scanId, i64 prevRisk,
                      const std::string &prevStatus);
    void recordRemove(const Entity &entity);
    i64 rollback(i64 count, Registry &registry);

private:
    std::deque<JournalEntry> entries_;
};

std::vector<std::string> lexTokenize(const std::string &line);
bool lexValidId(const std::string &token);
bool lexValidTarget(const std::string &token);
bool lexParseInt(const std::string &token, i64 low, i64 high, i64 &value);
bool lexSplitKv(const std::string &token, std::string &key, std::string &value);
bool lexSplitPredicate(const std::string &token, std::string &field,
                       std::string &op, std::string &value);

int domWeight(const std::string &category);
i64 domThreat(i64 risk, const std::string &category);
std::string domSeverity(i64 risk);
bool domAutoQuarantine(const Entity &entity);
bool domValidCategory(const std::string &category);
bool domValidStatus(const std::string &status);
Entity domNewEntity(const std::string &scanId, const std::string &target,
                    i64 risk, const std::string &category, i64 sizeKb,
                    const std::string &status);
std::vector<std::string> domCategoryNames();

Result opsRegister(Registry &registry, Journal &journal,
                   const std::vector<std::string> &tokens);
Result opsUpdate(Registry &registry, Journal &journal,
                 const std::vector<std::string> &tokens);
Result opsRemove(Registry &registry, Journal &journal,
                 const std::vector<std::string> &tokens);
Result opsRollback(Registry &registry, Journal &journal,
                   const std::vector<std::string> &tokens);

Result srchFilter(const Registry &registry,
                  const std::vector<std::string> &tokens);
Result srchLeaderboard(const Registry &registry,
                       const std::vector<std::string> &tokens);
Result metReport(const Registry &registry,
                 const std::vector<std::string> &tokens);

}  // namespace engine

#endif
