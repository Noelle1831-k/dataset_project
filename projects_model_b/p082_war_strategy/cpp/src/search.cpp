#include "common.hpp"

using namespace std;

namespace engine {

static int compareText(const string &left, const string &right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static i64 numericField(const Territory &territory, const string &field) {
    if (field == "income") {
        return territory.income;
    }
    if (field == "troops") {
        return territory.troops;
    }
    if (field == "defense") {
        return territory.defense;
    }
    if (field == "fort") {
        return territory.fort;
    }
    if (field == "develop") {
        return territory.develop;
    }
    return territory.gold;
}

vector<Territory> filterTerritories(const vector<Territory> &items,
                                    const map<string, string> &args) {
    const set<string> allowed = {
        "mode", "owner", "terrain", "min_income", "max_income", "min_troops",
        "max_troops", "sort", "dir", "limit",
    };
    allowOnly(args, allowed);
    string ownerFilter;
    string terrainFilter;
    const auto owner = args.find("owner");
    if (owner != args.end()) {
        ownerFilter = textArg(args, "owner");
    }
    const auto terrain = args.find("terrain");
    if (terrain != args.end()) {
        if (!terrainExists(terrain->second)) {
            fail(Status::BadArg, "terrain");
        }
        terrainFilter = terrain->second;
    }
    const i64 minIncome = optionalInt(args, "min_income", -1, 0, 10000);
    const i64 maxIncome = optionalInt(args, "max_income", -1, 0, 10000);
    const i64 minTroops = optionalInt(args, "min_troops", -1, 0, 1000000);
    const i64 maxTroops = optionalInt(args, "max_troops", -1, 0, 1000000);
    string sortField = "id";
    const auto sortArg = args.find("sort");
    if (sortArg != args.end()) {
        sortField = sortArg->second;
    }
    const set<string> sortFields = {
        "id", "owner", "terrain", "income", "troops", "defense", "fort",
        "develop", "gold",
    };
    if (sortFields.find(sortField) == sortFields.end()) {
        fail(Status::BadArg, "sort");
    }
    string direction = "asc";
    const auto dirArg = args.find("dir");
    if (dirArg != args.end()) {
        direction = dirArg->second;
    }
    if (direction != "asc" && direction != "desc") {
        fail(Status::BadArg, "dir");
    }
    const i64 limit = optionalInt(args, "limit", 1000, 0, 1000);
    vector<Territory> rows;
    for (const Territory &territory : items) {
        if (!ownerFilter.empty() && territory.owner != ownerFilter) {
            continue;
        }
        if (!terrainFilter.empty() && territory.terrain != terrainFilter) {
            continue;
        }
        if (minIncome >= 0 && territory.income < minIncome) {
            continue;
        }
        if (maxIncome >= 0 && territory.income > maxIncome) {
            continue;
        }
        if (minTroops >= 0 && territory.troops < minTroops) {
            continue;
        }
        if (maxTroops >= 0 && territory.troops > maxTroops) {
            continue;
        }
        rows.push_back(territory);
    }
    const bool descending = direction == "desc";
    sort(rows.begin(), rows.end(), [&](const Territory &left,
                                       const Territory &right) {
        int order = 0;
        if (sortField == "id") {
            order = compareText(left.id, right.id);
        } else if (sortField == "owner") {
            order = compareText(left.owner, right.owner);
        } else if (sortField == "terrain") {
            order = compareText(left.terrain, right.terrain);
        } else {
            const i64 leftValue = numericField(left, sortField);
            const i64 rightValue = numericField(right, sortField);
            order = leftValue < rightValue ? -1 : (leftValue > rightValue ? 1 : 0);
        }
        if (descending) {
            order = -order;
        }
        if (order != 0) {
            return order < 0;
        }
        return left.id < right.id;
    });
    if (rows.size() > static_cast<size_t>(limit)) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

vector<OwnerScore> leaderboard(const vector<OwnerTotal> &totals,
                               const map<string, string> &args) {
    const i64 k = optionalInt(args, "k", 1000, 1, 1000);
    vector<OwnerScore> rows;
    for (const OwnerTotal &total : totals) {
        OwnerScore row;
        row.owner = total.owner;
        row.territories = total.territories;
        row.troops = total.troops;
        row.income = total.income;
        row.gold = total.gold;
        row.defense = total.defense;
        row.fort = total.fort;
        row.develop = total.develop;
        row.score = total.income * 10 + total.troops * 3
            + total.defense * 2 + total.fort * 100 + total.develop * 150;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const OwnerScore &left,
                                     const OwnerScore &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.troops != right.troops) {
            return left.troops > right.troops;
        }
        return left.owner < right.owner;
    });
    if (rows.size() > static_cast<size_t>(k)) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}

}  // namespace engine
