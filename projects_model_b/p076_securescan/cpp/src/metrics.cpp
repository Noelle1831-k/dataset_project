#include "common.hpp"

using namespace std;

namespace engine {

namespace {

i64 medianOf(const vector<i64> &sorted) {
    size_t size = sorted.size();
    if (size == 0) {
        return 0;
    }
    size_t middle = size / 2;
    if (size % 2 == 1) {
        return sorted[middle];
    }
    return (sorted[middle - 1] + sorted[middle]) / 2;
}

i64 percentile90(const vector<i64> &sorted) {
    i64 size = static_cast<i64>(sorted.size());
    if (size == 0) {
        return 0;
    }
    i64 index = (size * 90 + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index > size - 1) {
        index = size - 1;
    }
    return sorted[static_cast<size_t>(index)];
}

string topCategory(const vector<Entity> &entities) {
    if (entities.empty()) {
        return "NONE";
    }
    map<string, i64> counts;
    for (const Entity &entity : entities) {
        counts[entity.category] += 1;
    }
    string bestName = "NONE";
    i64 bestCount = -1;
    for (const string &name : domCategoryNames()) {
        auto found = counts.find(name);
        if (found != counts.end() && found->second > bestCount) {
            bestName = name;
            bestCount = found->second;
        }
    }
    return bestName;
}

}  // namespace

Result metReport(const Registry &registry, const vector<string> &tokens) {
    if (tokens.size() > 2) {
        return resErr("SYNTAX");
    }
    vector<Entity> entities = registry.all();
    if (tokens.size() == 2) {
        const string &scanId = tokens[1];
        if (!lexValidId(scanId)) {
            return resErr("BAD_ID");
        }
        Entity entity;
        if (!registry.get(scanId, entity)) {
            return resErr("NO_ID");
        }
        vector<i64> threats;
        for (const Entity &item : entities) {
            threats.push_back(domThreat(item.risk, item.category));
        }
        i64 mine = domThreat(entity.risk, entity.category);
        i64 fewer = 0;
        for (i64 value : threats) {
            if (value < mine) {
                fewer += 1;
            }
        }
        i64 pct = (1000 * fewer) / static_cast<i64>(threats.size());
        Result result;
        result.lines.push_back(
            "REPORT " + entity.scanId + " target=" + entity.target +
            " risk=" + to_string(entity.risk) + " threat=" + to_string(mine) +
            " severity=" + domSeverity(entity.risk) + " status=" + entity.status +
            " size=" + to_string(entity.sizeKb) + " pct=" + to_string(pct) +
            " autoq=" + to_string(domAutoQuarantine(entity) ? 1 : 0));
        return result;
    }
    if (entities.empty()) {
        return resLine("STATS count=0 open=0 quarantined=0 critical=0 "
                       "mean=0 median=0 p90=0 top=NONE");
    }
    vector<i64> risks;
    for (const Entity &entity : entities) {
        risks.push_back(entity.risk);
    }
    sort(risks.begin(), risks.end());
    i64 sum = 0;
    for (i64 value : risks) {
        sum += value;
    }
    i64 size = static_cast<i64>(entities.size());
    i64 total = 0;
    i64 open = 0;
    i64 quarantined = 0;
    i64 critical = 0;
    registry.counts(total, open, quarantined, critical);
    Result result;
    result.lines.push_back(
        "STATS count=" + to_string(total) + " open=" + to_string(open) +
        " quarantined=" + to_string(quarantined) +
        " critical=" + to_string(critical) + " mean=" + to_string(sum / size) +
        " median=" + to_string(medianOf(risks)) + " p90=" +
        to_string(percentile90(risks)) + " top=" + topCategory(entities));
    return result;
}

}  // namespace engine
