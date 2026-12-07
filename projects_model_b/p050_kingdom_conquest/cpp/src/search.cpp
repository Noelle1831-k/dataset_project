#include "common.hpp"

using namespace std;

namespace engine {

FilterQuery parseQuery(const Args &args) {
    onlyKeys(args, {"owned", "min_def", "sort", "top"});
    FilterQuery query;
    if (hasKey(args, "owned")) {
        query.owned = parseWord(args.at("owned"));
    }
    if (query.owned != "any" && query.owned != "yes" && query.owned != "no") {
        fail(Status::BadArg, "ARG");
    }
    query.minDef = optInt(args, "min_def", 0);
    if (query.minDef < 0 || query.minDef > 10000) {
        fail(Status::BadArg, "RANGE");
    }
    if (hasKey(args, "sort")) {
        query.sort = parseWord(args.at("sort"));
    }
    if (!isSortKey(query.sort)) {
        fail(Status::BadArg, "ARG");
    }
    query.top = optInt(args, "top", 0);
    if (query.top < 0 || query.top > 100) {
        fail(Status::BadArg, "RANGE");
    }
    return query;
}

vector<Province> selectProvinces(const State &state, const FilterQuery &query) {
    vector<Province> rows;
    for (const Province &row : WORLD) {
        bool owned = isOwned(state, row.id);
        if (query.owned == "yes" && !owned) {
            continue;
        }
        if (query.owned == "no" && owned) {
            continue;
        }
        if (row.defense < query.minDef) {
            continue;
        }
        rows.push_back(row);
    }
    if (query.sort == "id") {
        sort(rows.begin(), rows.end(), [](const Province &left, const Province &right) {
            return left.id < right.id;
        });
    } else {
        sort(rows.begin(), rows.end(), [&query](const Province &left, const Province &right) {
            i64 a = query.sort == "def" ? left.defense
                : query.sort == "income" ? left.income : left.loot;
            i64 b = query.sort == "def" ? right.defense
                : query.sort == "income" ? right.income : right.loot;
            if (a != b) {
                return a > b;
            }
            return left.id < right.id;
        });
    }
    if (query.top > 0 && static_cast<i64>(rows.size()) > query.top) {
        rows.resize(static_cast<size_t>(query.top));
    }
    return rows;
}

vector<string> renderFilter(const State &state, const Args &args) {
    FilterQuery query = parseQuery(args);
    vector<Province> rows = selectProvinces(state, query);
    ostringstream out;
    out << "OK FILTER count=" << rows.size();
    vector<string> lines = {out.str()};
    i64 rank = 1;
    for (const Province &row : rows) {
        ostringstream item;
        item << "T rank=" << rank << " id=" << row.id << " name=" << row.name
             << " def=" << row.defense << " income=" << row.income
             << " loot=" << row.loot << " owned=" << (isOwned(state, row.id) ? 1 : 0);
        lines.push_back(item.str());
        rank += 1;
    }
    return lines;
}

}  // namespace engine
