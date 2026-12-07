#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::srchFilter(Registry &registry, const vector<string> &args) {
    KeyValues kv;
    lexParseKv(args, {"status", "min_flow"}, kv);
    string status = lexGet(kv, "status");
    if (status != "open" && status != "closed" && status != "all") throw runtime_error("ARG");
    string raw = kv.data.count("min_flow") ? kv.data.at("min_flow") : "0";
    i64 minimum = lexDecodeInt(raw, 0, 1000000000LL);
    vector<Road> rows;
    for (const Road &road : registry.ordered()) {
        if ((status == "all" || domStatus(road) == status) && road.flow >= minimum) {
            rows.push_back(road);
        }
    }
    string ids;
    for (size_t index = 0; index < rows.size(); ++index) {
        if (index) ids += ",";
        ids += rows[index].id;
    }
    return {"OK FILTER status=" + status + " count=" + to_string(rows.size()) +
            " roads=" + (ids.empty() ? "-" : ids)};
}

vector<Road> engine::srchTop(Registry &registry, i64 limit) {
    vector<Road> rows;
    for (const Road &road : registry.ordered()) {
        if (!road.closed) rows.push_back(road);
    }
    sort(rows.begin(), rows.end(), [](const Road &left, const Road &right) {
        if (domCongestion(left) != domCongestion(right)) return domCongestion(left) > domCongestion(right);
        if (left.accidents != right.accidents) return left.accidents > right.accidents;
        return left.id < right.id;
    });
    if (static_cast<i64>(rows.size()) > limit) rows.resize(static_cast<size_t>(limit));
    return rows;
}

string engine::srchRenderTop(Registry &registry, i64 limit) {
    vector<Road> rows = srchTop(registry, limit);
    string ids;
    for (size_t index = 0; index < rows.size(); ++index) {
        if (index) ids += ",";
        ids += rows[index].id;
    }
    return ids.empty() ? "-" : ids;
}
