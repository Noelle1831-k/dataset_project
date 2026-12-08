#include "common.hpp"

using namespace std;

namespace engine {

namespace {

[[noreturn]] void search_fail(Status code, const string &detail) {
    throw CliError{code, detail};
}

int compare_values(const Entity &left, const Entity &right, const string &sort_key) {
    if (sort_key == "bytes") {
        return left.bytes < right.bytes ? -1 : (left.bytes > right.bytes ? 1 : 0);
    }
    if (sort_key == "files") {
        return left.files < right.files ? -1 : (left.files > right.files ? 1 : 0);
    }
    if (sort_key == "depth") {
        return left.depth < right.depth ? -1 : (left.depth > right.depth ? 1 : 0);
    }
    if (sort_key == "path") {
        return left.path.compare(right.path);
    }
    return left.id.compare(right.id);
}

}  // namespace

Criteria search_parse(const map<string, string> &pairs) {
    Criteria criteria;
    auto it = pairs.find("tier");
    if (it != pairs.end()) {
        criteria.has_tier = true;
        criteria.tier = lex_tier(it->second);
    }
    it = pairs.find("status");
    if (it != pairs.end()) {
        criteria.has_status = true;
        criteria.status = lex_status(it->second);
    }
    it = pairs.find("min_bytes");
    criteria.min_bytes = lex_int(it == pairs.end() ? string("0") : it->second,
                                 "min_bytes", 0, BYTES_MAX);
    it = pairs.find("max_bytes");
    criteria.max_bytes = lex_int(it == pairs.end() ? to_string(BYTES_MAX) : it->second,
                                 "max_bytes", 0, BYTES_MAX);
    it = pairs.find("depth");
    if (it != pairs.end()) {
        criteria.has_depth = true;
        criteria.depth = lex_int(it->second, "depth", 0, DEPTH_MAX);
    }
    it = pairs.find("sort");
    criteria.sort = lex_choice(it == pairs.end() ? string("bytes") : it->second,
                               "sort", {"bytes", "files", "depth", "path", "id"});
    it = pairs.find("order");
    criteria.order = lex_choice(it == pairs.end() ? string("desc") : it->second,
                                "order", {"asc", "desc"});
    it = pairs.find("limit");
    criteria.limit = lex_int(it == pairs.end() ? string("5") : it->second,
                             "limit", 1, LIMIT_MAX);
    if (criteria.min_bytes > criteria.max_bytes) {
        search_fail(Status::Range, "min_bytes exceeds max_bytes");
    }
    return criteria;
}

bool search_matches(const Entity &entity, const Criteria &criteria) {
    if (criteria.has_tier && entity.tier != criteria.tier) {
        return false;
    }
    if (criteria.has_status && entity.status != criteria.status) {
        return false;
    }
    if (criteria.has_depth && entity.depth != criteria.depth) {
        return false;
    }
    return entity.bytes >= criteria.min_bytes && entity.bytes <= criteria.max_bytes;
}

vector<Entity> search_order(const vector<Entity> &entities, const string &sort_key,
                            const string &order) {
    vector<Entity> rows = entities;
    bool descending = order == "desc";
    stable_sort(rows.begin(), rows.end(), [&](const Entity &left, const Entity &right) {
        int primary = compare_values(left, right, sort_key);
        if (primary != 0) {
            return descending ? primary > 0 : primary < 0;
        }
        return left.id < right.id;
    });
    return rows;
}

FilterResult search_filter(const Registry &registry, const map<string, string> &pairs) {
    Criteria criteria = search_parse(pairs);
    vector<Entity> matched;
    for (const Entity &entity : registry.sorted_entities()) {
        if (search_matches(entity, criteria)) {
            matched.push_back(entity);
        }
    }
    vector<Entity> ranked = search_order(matched, criteria.sort, criteria.order);
    FilterResult result;
    result.count = static_cast<i64>(ranked.size());
    for (const Entity &entity : ranked) {
        result.total += entity.bytes;
    }
    i64 shown = criteria.limit < result.count ? criteria.limit : result.count;
    for (i64 index = 0; index < shown; ++index) {
        result.rows.emplace_back(index + 1, ranked[static_cast<size_t>(index)]);
    }
    return result;
}

vector<Entity> search_ancestors(const Registry &registry) {
    return search_order(registry.sorted_entities(), "bytes", "desc");
}

pair<i64, i64> search_rank(const Registry &registry, const string &id) {
    vector<Entity> ranked = search_ancestors(registry);
    for (size_t index = 0; index < ranked.size(); ++index) {
        if (ranked[index].id == id) {
            return {static_cast<i64>(index) + 1, static_cast<i64>(ranked.size())};
        }
    }
    search_fail(Status::NotFound, "unknown id");
}

}  // namespace engine
