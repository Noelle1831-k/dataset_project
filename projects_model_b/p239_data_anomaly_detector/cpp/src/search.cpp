#include "common.hpp"
using namespace std;
using namespace engine;

Query engine::parse_query(const Pairs &pairs) {
    allow_keys(pairs, initializer_list<const char *>{},
               initializer_list<const char *>{"filter", "sort", "order", "limit"});
    Query query{"all", "id", "asc", 100};
    auto filter = pairs.values.find("filter");
    auto sort = pairs.values.find("sort");
    auto order = pairs.values.find("order");
    auto limit = pairs.values.find("limit");
    if (filter != pairs.values.end()) query.filter = filter->second;
    if (sort != pairs.values.end()) query.sort = sort->second;
    if (order != pairs.values.end()) query.order = order->second;
    if (limit != pairs.values.end()) query.limit = static_cast<int>(decode_int(limit->second, 1, 100));
    set<string> filters{"all", "flagged", "clean"};
    set<string> sorts{"id", "name", "baseline", "points", "anomalies", "score"};
    set<string> orders{"asc", "desc"};
    if (!filters.count(query.filter) || !sorts.count(query.sort) || !orders.count(query.order)) throw LexError{Status::BadArg};
    return query;
}

i64 engine::sort_primary(const Entity &entity, const string &key) {
    if (key == "baseline") return entity.baseline;
    if (key == "points") return static_cast<i64>(entity.points.size());
    if (key == "anomalies") return entity.anomaly_count();
    if (key == "score") return entity_score(entity);
    return 0;
}

vector<Entity> engine::filter_rows(const Registry &registry, const Query &query) {
    vector<Entity> rows;
    for (const Entity &entity : registry.ordered()) {
        bool flagged = entity.anomaly_count() > 0;
        if (query.filter == "flagged" && !flagged) continue;
        if (query.filter == "clean" && flagged) continue;
        rows.push_back(entity);
    }
    return rows;
}

vector<Entity> engine::select_entities(const Registry &registry, const Query &query) {
    vector<Entity> rows = filter_rows(registry, query);
    auto compare = [&query](const Entity &left, const Entity &right) -> bool {
        int result = 0;
        if (query.sort == "id") result = left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
        else if (query.sort == "name") result = left.name < right.name ? -1 : left.name > right.name ? 1 : 0;
        else {
            i64 lv = sort_primary(left, query.sort), rv = sort_primary(right, query.sort);
            result = lv < rv ? -1 : lv > rv ? 1 : 0;
        }
        if (result == 0 && query.sort != "id") return left.ident < right.ident;
        if (query.order == "desc") result = -result;
        return result < 0;
    };
    sort(rows.begin(), rows.end(), compare);
    if (static_cast<int>(rows.size()) > query.limit) rows.resize(static_cast<size_t>(query.limit));
    return rows;
}

vector<string> engine::list_entities(const Registry &registry, const Pairs &pairs) {
    Query query = parse_query(pairs);
    vector<Entity> rows = select_entities(registry, query);
    vector<string> lines{"OK LIST n=" + to_string(rows.size())};
    for (const Entity &entity : rows) lines.push_back(render_item(entity));
    return lines;
}
