#ifndef P195_COMMON_HPP
#define P195_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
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
inline constexpr i64 kMaxInt = 100000000;
inline constexpr std::size_t kMaxReps = 4096;
inline constexpr std::size_t kMaxTerritories = 4096;
inline constexpr std::size_t kMaxJournal = 8192;

enum class Status { Ok, BadArg, NotFound, Duplicate, Empty, Capacity, Syntax, Unknown };

struct Representative {
    std::string rep_id;
    std::string name;
    std::string region;
    i64 quota = 0;
};

struct Territory {
    std::string territory_id;
    std::string rep_id;
    std::string region;
    i64 potential = 0;
    i64 target = 1;
    i64 actual = 0;
    std::string status = "active";
};

struct OpsResult {
    bool ok = false;
    Status code = Status::Ok;
    std::string line;
};

struct Registry {
    std::unordered_map<std::string, Representative> representatives;
    std::unordered_map<std::string, Territory> territories;

    bool addRepresentative(const Representative& rep);
    const Representative* findRepresentative(const std::string& rep_id) const;
    bool putTerritory(const Territory& territory);
    const Territory* findTerritory(const std::string& territory_id) const;
    void discardTerritory(const std::string& territory_id);
    std::vector<Territory> allTerritories() const;
};

struct JournalEntry {
    std::string kind;
    std::string territory_id;
    Territory before;
    bool has_before = false;
};

struct Journal {
    std::deque<JournalEntry> entries;

    bool record(const std::string& kind, const std::string& territory_id,
                const Territory* before);
    std::size_t available() const;
    std::vector<JournalEntry> takeSteps(int steps);
};

struct FilterSpec {
    bool has_region = false;
    std::string region;
    bool has_rep = false;
    std::string rep;
    std::string status = "active";
    bool has_min_potential = false;
    i64 min_potential = 0;
    bool has_max_potential = false;
    i64 max_potential = 0;
    bool has_min_score = false;
    i64 min_score = 0;
    bool has_max_score = false;
    i64 max_score = 0;
    std::string sort = "id";
    std::string order = "asc";
    int limit = 0;
};

struct LeaderboardRow {
    std::string rep;
    i64 actual = 0;
    i64 target = 0;
    i64 potential = 0;
    i64 count = 0;
    i64 score = 0;
};

std::vector<std::string> splitTokens(const std::string& line);
bool parseUint(const std::string& token, i64& value);
bool validIdent(const std::string& token);
bool validName(const std::string& token);
bool normalizeRegion(const std::string& token, std::string& region);
bool parseKV(const std::string& token, std::string& key, std::string& value);
bool parseEnum(const std::string& token, const std::vector<std::string>& allowed,
               std::string& value);
std::string upperWord(const std::string& token);

bool buildRepresentative(const std::string& rep_id, const std::string& name,
                         const std::string& region, i64 quota, Representative& out);
bool buildTerritory(const std::string& territory_id, const std::string& rep_id,
                    const std::string& region, i64 potential, i64 target,
                    i64 actual, Territory& out);
i64 territoryScore(const Territory& territory);
std::string canonicalTerritory(const Territory& territory);

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    OpsResult registerRepresentative(const std::string& rep_id, const std::string& name,
                                     const std::string& region, const std::string& quota_text);
    OpsResult assign(const std::string& territory_id, const std::string& rep_id,
                     const std::string& region, const std::string& potential_text,
                     const std::string& target_text);
    OpsResult update(const std::string& territory_id,
                     const std::vector<std::pair<std::string, std::string>>& changes);
    OpsResult remove(const std::string& territory_id);
    OpsResult rollback(i64 steps);

private:
    Registry& registry_;
    Journal& journal_;
    bool save(const std::string& kind, const std::string& territory_id,
              const Territory* before);
};

bool parseFilter(const std::vector<std::string>& args, FilterSpec& spec);
bool matches(const Territory& territory, const FilterSpec& spec);
std::vector<Territory> select(const std::vector<Territory>& territories,
                              const FilterSpec& spec);
int compareIds(const std::string& left, const std::string& right);

i64 meanScore(const std::vector<Territory>& territories);
i64 medianPotential(const std::vector<Territory>& territories);
std::vector<std::string> renderFilter(const std::vector<Territory>& territories);
std::vector<LeaderboardRow> aggregate(const std::vector<Territory>& territories);
std::vector<std::string> leaderboard(const std::vector<Territory>& territories,
                                     int limit, const std::string& metric);

}  // namespace engine

#endif
