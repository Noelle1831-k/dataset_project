#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool compareEntities(const Entity &left, const Entity &right,
                     const string &key, bool descending) {
    if (key == "name") {
        if (left.name != right.name) {
            return descending ? left.name > right.name : left.name < right.name;
        }
    } else {
        i64 a = left.orbitKm;
        i64 b = right.orbitKm;
        if (key == "radius") {
            a = left.radiusKm;
            b = right.radiusKm;
        } else if (key == "period") {
            a = left.periodDays;
            b = right.periodDays;
        }
        if (a != b) {
            return descending ? a > b : a < b;
        }
    }
    return left.ident < right.ident;
}

Status selectEntities(Registry &registry, const string &parentFilter,
                      const string &kindFilter, vector<Entity> &selected) {
    if (!kindFilter.empty() && !kindValid(kindFilter)) {
        return Status::BadArg;
    }
    selected.clear();
    for (const Entity &entity : registry.entities()) {
        if (!kindFilter.empty() && entity.kind != kindFilter) {
            continue;
        }
        if (!parentFilter.empty() && entity.parent != parentFilter) {
            continue;
        }
        selected.push_back(entity);
    }
    return Status::Ok;
}

}  // namespace

Status engine::filterCommand(Registry &registry, const Args &args,
                             vector<string> &lines) {
    Status status = rejectUnknown(args, {"kind", "parent", "sort", "order", "limit"});
    if (status != Status::Ok) {
        return status;
    }
    const auto kindIt = args.find("kind");
    const auto parentIt = args.find("parent");
    const string kind = kindIt == args.end() ? "" : kindIt->second;
    const string parent = parentIt == args.end() ? "" : parentIt->second;
    vector<Entity> selected;
    status = selectEntities(registry, parent, kind, selected);
    if (status != Status::Ok) {
        return status;
    }
    const auto sortIt = args.find("sort");
    const auto orderIt = args.find("order");
    const string sortKey = sortIt == args.end() ? "orbit" : sortIt->second;
    const string order = orderIt == args.end() ? "asc" : orderIt->second;
    if (!(sortKey == "orbit" || sortKey == "radius" || sortKey == "period" || sortKey == "name")
        || !(order == "asc" || order == "desc")) {
        return Status::BadArg;
    }
    sort(selected.begin(), selected.end(), [&](const Entity &left, const Entity &right) {
        return compareEntities(left, right, sortKey, order == "desc");
    });
    size_t limit = selected.size();
    const auto limitIt = args.find("limit");
    if (limitIt != args.end()) {
        i64 parsed = 0;
        if (parseInteger(limitIt->second, 1, 1000, parsed) != Status::Ok) {
            return Status::BadArg;
        }
        limit = min(limit, static_cast<size_t>(parsed));
    }
    lines.clear();
    lines.push_back("COUNT " + to_string(limit));
    for (size_t index = 0; index < limit; ++index) {
        lines.push_back(entityLine(selected[index], -1, "BODY"));
    }
    return Status::Ok;
}

Status engine::leaderboardCommand(Registry &registry, const Args &args,
                                  vector<string> &lines) {
    Status status = rejectUnknown(args, {"metric", "top", "kind", "parent"});
    if (status != Status::Ok) {
        return status;
    }
    const auto metricIt = args.find("metric");
    if (metricIt == args.end()) {
        return Status::BadArg;
    }
    const string metric = metricIt->second;
    if (!(metric == "radius" || metric == "orbit" || metric == "period")) {
        return Status::BadArg;
    }
    const auto kindIt = args.find("kind");
    const auto parentIt = args.find("parent");
    const string kind = kindIt == args.end() ? "" : kindIt->second;
    const string parent = parentIt == args.end() ? "" : parentIt->second;
    vector<Entity> selected;
    status = selectEntities(registry, parent, kind, selected);
    if (status != Status::Ok) {
        return status;
    }
    size_t top = 5;
    const auto topIt = args.find("top");
    if (topIt != args.end()) {
        i64 parsed = 0;
        if (parseInteger(topIt->second, 1, 100, parsed) != Status::Ok) {
            return Status::BadArg;
        }
        top = static_cast<size_t>(parsed);
    }
    sort(selected.begin(), selected.end(), [&](const Entity &left, const Entity &right) {
        return compareEntities(left, right, metric, true);
    });
    vector<i64> values;
    values.reserve(selected.size());
    for (const Entity &entity : selected) {
        i64 value = 0;
        metricValue(entity, metric, value);
        values.push_back(value);
    }
    const size_t shown = min(top, selected.size());
    lines.clear();
    lines.push_back("COUNT " + to_string(shown));
    for (size_t index = 0; index < shown; ++index) {
        const Entity &entity = selected[index];
        i64 value = 0;
        metricValue(entity, metric, value);
        lines.push_back("RANK " + to_string(index + 1) + " id=" + entity.ident
                        + " name=" + entity.name + " " + metric + "=" + to_string(value));
    }
    lines.push_back(statsLine(metric, computeStats(values)));
    return Status::Ok;
}
