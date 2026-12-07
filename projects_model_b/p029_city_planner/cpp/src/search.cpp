#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

namespace {
const vector<string> LIST_SORTS = {"id", "level", "tax", "capacity", "jobs", "district"};
const vector<string> RANK_SORTS = {"score", "capacity", "jobs", "tax"};

i64 rowValue(const Building &building, const string &key) {
    if (key == "level") return building.level;
    if (key == "tax") return buildingTax(building);
    if (key == "capacity") return buildingCapacity(building);
    return buildingJobs(building);
}

i64 rankValue(const DistrictRow &row, const string &key) {
    if (key == "capacity") return row.capacity;
    if (key == "jobs") return row.jobs;
    if (key == "tax") return row.tax;
    return row.score;
}

vector<Building> sortRows(vector<Building> rows, const string &key,
                          const string &order) {
    int direction = order == "desc" ? -1 : 1;
    sort(rows.begin(), rows.end(), [&](const Building &left, const Building &right) {
        int primary = 0;
        if (key == "id") primary = left.ident < right.ident ? -1 : (left.ident > right.ident);
        else if (key == "district") {
            primary = left.district < right.district ? -1 : (left.district > right.district);
        } else {
            i64 difference = rowValue(left, key) - rowValue(right, key);
            primary = difference < 0 ? -1 : (difference > 0);
        }
        if (primary != 0) return primary * direction < 0;
        if (key == "id") return false;
        return left.ident < right.ident;
    });
    return rows;
}

vector<string> queryList(const Registry &registry,
                         const map<string, string> &fields) {
    bool hasKind = hasField(fields, "kind");
    Kind kind = Kind::Res;
    if (hasKind) kind = parseKind(fields.at("kind"));
    string district = parseIdent(fields, "district", false);
    if (!district.empty()) {
        transform(district.begin(), district.end(), district.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });
    }
    string sortKey = parseChoice(fields, "sort", LIST_SORTS, "id", "SORT");
    string order = parseChoice(fields, "order", {"asc", "desc"}, "asc", "MODE");
    int limit = static_cast<int>(parseInt(fields, "limit", 20, 1, 50));
    vector<Building> rows;
    for (const Building &building : registry.ordered()) {
        if (hasKind && building.kind != kind) continue;
        if (!district.empty() && building.district != district) continue;
        rows.push_back(building);
    }
    vector<Building> selected = sortRows(rows, sortKey, order);
    if (static_cast<int>(selected.size()) > limit) selected.resize(limit);
    vector<string> lines;
    for (const Building &building : selected) lines.push_back(renderRow(building));
    lines.push_back("COUNT matched=" + to_string(rows.size()) +
                    " shown=" + to_string(selected.size()));
    return lines;
}

vector<string> queryRank(const Registry &registry,
                         const map<string, string> &fields) {
    string sortKey = parseChoice(fields, "sort", RANK_SORTS, "score", "SORT");
    string order = parseChoice(fields, "order", {"asc", "desc"}, "desc", "MODE");
    int limit = static_cast<int>(parseInt(fields, "limit", 10, 1, 50));
    vector<DistrictRow> rows = collectDistricts(registry);
    int direction = order == "desc" ? -1 : 1;
    sort(rows.begin(), rows.end(), [&](const DistrictRow &left, const DistrictRow &right) {
        i64 primary = rankValue(left, sortKey) - rankValue(right, sortKey);
        if (primary != 0) return primary * direction < 0;
        return left.district < right.district;
    });
    vector<string> lines;
    for (size_t index = 0; index < rows.size() && static_cast<int>(index) < limit; ++index) {
        lines.push_back(renderRank(static_cast<int>(index) + 1, rows[index]));
    }
    int shown = min(limit, static_cast<int>(rows.size()));
    lines.push_back("COUNT districts=" + to_string(rows.size()) +
                    " shown=" + to_string(shown));
    return lines;
}
}  // namespace

vector<DistrictRow> engine::collectDistricts(const Registry &registry) {
    map<string, DistrictRow> groups;
    for (const Building &building : registry.ordered()) {
        DistrictRow &row = groups[building.district];
        row.district = building.district;
        row.buildings += 1;
        row.capacity += buildingCapacity(building);
        row.jobs += buildingJobs(building);
        row.tax += buildingTax(building);
        row.upkeep += profileFor(building.kind).upkeep * building.level;
        row.score = districtScore(row);
    }
    vector<DistrictRow> rows;
    for (const auto &entry : groups) rows.push_back(entry.second);
    return rows;
}

vector<string> engine::runQuery(const Registry &registry,
                                const map<string, string> &fields) {
    if (!registry.active()) throw LexError("STATE");
    string mode = parseChoice(fields, "mode", {"summary", "list", "rank"},
                              "summary", "MODE");
    if (mode == "summary") {
        for (const string &key : {"kind", "district", "sort", "order", "limit"}) {
            if (hasField(fields, key)) throw LexError("SYNTAX");
        }
        return renderSummary(registry);
    }
    if (mode == "list") return queryList(registry, fields);
    return queryRank(registry, fields);
}
