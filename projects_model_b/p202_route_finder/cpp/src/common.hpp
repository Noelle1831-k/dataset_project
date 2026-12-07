#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok = 0, BadArg, BadId, BadField, BadMode, DupId,
    NotFound, NoRoute, RollbackRange, EmptyJournal, UnknownCmd
};

struct Road {
    std::string id;
    std::string from;
    std::string to;
    i64 distance = 0;
    i64 traffic = 0;
    i64 quality = 0;
};

struct FilterCriteria {
    bool has_from = false;
    bool has_to = false;
    std::string from_node;
    std::string to_node;
    i64 min_quality = 0;
    i64 max_traffic = 100;
    i64 limit = 5;
};

struct RouteResult {
    i64 cost = 0;
    i64 distance = 0;
    int hops = 0;
    std::vector<std::string> nodes;
};

struct RankItem {
    Road road;
    i64 score = 0;
};

struct ReportData {
    i64 roads = 0;
    i64 nodes = 0;
    i64 distance = 0;
    i64 avg_quality = 0;
    i64 median_traffic = 0;
    i64 p90_traffic = 0;
    std::string top;
};

std::string status_code(Status status);
bool valid_name(const std::string& text);
bool parse_int(const std::string& text, i64 low, i64 high, i64& out);
std::vector<std::string> tokenize(const std::string& line);
bool decode_pair(const std::string& token, std::string& key, std::string& value);
Status decode_fields(const std::vector<std::string>& tokens,
                     const std::vector<std::string>& allowed,
                     std::map<std::string, std::string>& fields);

const std::vector<std::string>& road_fields();
const std::vector<std::string>& route_modes();
const std::vector<std::string>& rank_modes();
bool field_bounds(const std::string& field, i64& low, i64& high);
bool road_is_valid(const Road& road);
Road create_road(const std::string& id, const std::string& from,
                 const std::string& to, i64 distance, i64 traffic, i64 quality);
std::string render_road(const Road& road);

class Repository {
public:
    const Road* find(const std::string& id) const;
    bool insert(const Road& road);
    bool remove(const std::string& id);
    bool replace(const Road& road);
    std::vector<Road> outgoing(const std::string& node) const;
    std::vector<Road> all_roads() const;
    i64 node_count() const;
    i64 size() const;
private:
    void reindex();
    std::map<std::string, Road> roads_;
    std::unordered_map<std::string, std::vector<Road>> outgoing_;
};

enum class JournalKind { Add, Remove, Update };

struct JournalEntry {
    JournalKind kind = JournalKind::Add;
    Road road;
};

class Journal {
public:
    void record_add(const Road& road);
    void record_remove(const Road& road);
    void record_update(const Road& road);
    Status rewind(i64 count, std::vector<JournalEntry>& undone);
    i64 size() const;
private:
    void append(JournalKind kind, const Road& road);
    std::vector<JournalEntry> entries_;
};

bool find_route(const Repository& repository, const std::string& start,
                const std::string& goal, const std::string& mode,
                RouteResult& result);
std::vector<Road> filter_roads(const Repository& repository,
                               const FilterCriteria& criteria);
i64 route_weight(const Road& road, const std::string& mode);
i64 efficiency_score(const Road& road);
i64 score_for_mode(const Road& road, const std::string& mode);
std::vector<RankItem> leaderboard(const Repository& repository,
                                  const std::string& mode, i64 limit);
ReportData build_report(const Repository& repository);
std::string render_report(const ReportData& data);

class Engine {
public:
    Engine(Repository& repository, Journal& journal);
    std::vector<std::string> add(const std::vector<std::string>& args) const;
    std::vector<std::string> update(const std::vector<std::string>& args) const;
    std::vector<std::string> remove(const std::vector<std::string>& args) const;
    std::vector<std::string> inspect(const std::vector<std::string>& args) const;
    std::vector<std::string> route(const std::vector<std::string>& args) const;
    std::vector<std::string> filter(const std::vector<std::string>& args) const;
    std::vector<std::string> leaderboard(const std::vector<std::string>& args) const;
    std::vector<std::string> rollback(const std::vector<std::string>& args);
    std::vector<std::string> report(const std::vector<std::string>& args) const;
private:
    Repository& repository_;
    Journal& journal_;
};
}  // namespace engine
