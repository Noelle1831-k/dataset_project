#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool has(const map<string, string> &pairs, const string &key) {
    return pairs.count(key) != 0;
}

Status choice(const string &text, const set<string> &allowed, string &value) {
    string lowered = text;
    for (char &ch : lowered) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (allowed.count(lowered) == 0) return Status::BadArg;
    value = lowered;
    return Status::Ok;
}

bool matches(const Entity &entity, const FilterQuery &query) {
    if (query.has_id && entity.id != query.id) return false;
    if (query.has_category && entity.category != query.category) return false;
    if (query.has_min_reach && entity.reach < query.min_reach) return false;
    if (query.has_max_reach && entity.reach > query.max_reach) return false;
    const i64 score = trend_score(entity);
    if (query.has_min_score && score < query.min_score) return false;
    if (query.has_max_score && score > query.max_score) return false;
    if (query.has_sentiment && entity.sentiment != query.sentiment) return false;
    return true;
}

bool before(const Entity &left, const Entity &right, const string &sort, bool desc) {
    if (sort == "id") return desc ? left.id > right.id : left.id < right.id;
    const i64 a = sort == "reach" ? left.reach
                  : sort == "sentiment" ? left.sentiment : trend_score(left);
    const i64 b = sort == "reach" ? right.reach
                  : sort == "sentiment" ? right.sentiment : trend_score(right);
    if (a != b) return desc ? a > b : a < b;
    return left.id < right.id;
}
}  // namespace

Status engine::decode_filter(const vector<string> &tokens, FilterQuery &query) {
    const set<string> allowed = {"id", "category", "min_reach", "max_reach",
                                 "min_score", "max_score", "sentiment", "sort",
                                 "order", "limit"};
    map<string, string> pairs;
    Status status = parse_pairs(tokens, allowed, pairs);
    if (status != Status::Ok) return status;
    query = FilterQuery{};
    if (has(pairs, "id")) {
        if (!valid_word(pairs["id"], 16, "_")) return Status::BadArg;
        query.has_id = true;
        query.id = pairs["id"];
    }
    if (has(pairs, "category")) {
        status = parse_category(pairs["category"], query.category);
        if (status != Status::Ok) return status;
        query.has_category = true;
    }
    if (has(pairs, "min_reach")) {
        status = parse_int(pairs["min_reach"], 0, 1000000, query.min_reach);
        if (status != Status::Ok) return status;
        query.has_min_reach = true;
    }
    if (has(pairs, "max_reach")) {
        status = parse_int(pairs["max_reach"], 0, 1000000, query.max_reach);
        if (status != Status::Ok) return status;
        query.has_max_reach = true;
    }
    if (has(pairs, "min_score")) {
        status = parse_int(pairs["min_score"], 0, 2000000, query.min_score);
        if (status != Status::Ok) return status;
        query.has_min_score = true;
    }
    if (has(pairs, "max_score")) {
        status = parse_int(pairs["max_score"], 0, 2000000, query.max_score);
        if (status != Status::Ok) return status;
        query.has_max_score = true;
    }
    if (has(pairs, "sentiment")) {
        status = parse_int(pairs["sentiment"], -100, 100, query.sentiment);
        if (status != Status::Ok) return status;
        query.has_sentiment = true;
    }
    if (has(pairs, "sort")) {
        status = choice(pairs["sort"], {"score", "reach", "sentiment", "id"}, query.sort);
        if (status != Status::Ok) return status;
    }
    if (has(pairs, "order")) {
        status = choice(pairs["order"], {"asc", "desc"}, query.order);
        if (status != Status::Ok) return status;
    }
    if (has(pairs, "limit")) {
        status = parse_int(pairs["limit"], 1, 500, query.limit);
        if (status != Status::Ok) return status;
    }
    return Status::Ok;
}

vector<Entity> engine::select_records(const vector<Entity> &items,
                                      const FilterQuery &query) {
    vector<Entity> found;
    for (const Entity &entity : items) {
        if (matches(entity, query)) found.push_back(entity);
    }
    const bool desc = query.order == "desc";
    sort(found.begin(), found.end(), [&query, desc](const Entity &left, const Entity &right) {
        return before(left, right, query.sort, desc);
    });
    const size_t keep = static_cast<size_t>(query.limit);
    if (found.size() > keep) found.resize(keep);
    return found;
}

vector<string> engine::run_filter(const vector<Entity> &items,
                                  const vector<string> &tokens) {
    FilterQuery query;
    Status status = decode_filter(tokens, query);
    if (status != Status::Ok) return {error_line(status)};
    const vector<Entity> found = select_records(items, query);
    vector<string> lines = {"FILTER count=" + to_string(found.size())};
    for (const Entity &entity : found) {
        lines.push_back("ITEM id=" + entity.id + " topic=" + entity.topic
                        + " category=" + entity.category
                        + " sentiment=" + to_string(entity.sentiment)
                        + " reach=" + to_string(entity.reach)
                        + " engagement=" + to_string(entity.engagement)
                        + " score=" + to_string(trend_score(entity)));
    }
    return lines;
}

vector<string> engine::leaderboard(const vector<Entity> &items,
                                   const vector<string> &tokens) {
    const set<string> allowed = {"category", "k"};
    map<string, string> pairs;
    Status status = parse_pairs(tokens, allowed, pairs);
    if (status != Status::Ok) return {error_line(status)};
    bool has_category = false;
    string category;
    if (has(pairs, "category")) {
        status = parse_category(pairs["category"], category);
        if (status != Status::Ok) return {error_line(status)};
        has_category = true;
    }
    i64 k = 5;
    if (has(pairs, "k")) {
        status = parse_int(pairs["k"], 1, 500, k);
        if (status != Status::Ok) return {error_line(status)};
    }
    vector<Entity> pool;
    for (const Entity &entity : items) {
        if (!has_category || entity.category == category) pool.push_back(entity);
    }
    sort(pool.begin(), pool.end(), [](const Entity &left, const Entity &right) {
        const i64 a = trend_score(left);
        const i64 b = trend_score(right);
        if (a != b) return a > b;
        return left.id < right.id;
    });
    const size_t keep = static_cast<size_t>(k);
    if (pool.size() > keep) pool.resize(keep);
    vector<string> lines = {"LEADERBOARD count=" + to_string(pool.size())};
    for (size_t index = 0; index < pool.size(); ++index) {
        lines.push_back("RANK " + to_string(index + 1) + " id=" + pool[index].id
                        + " score=" + to_string(trend_score(pool[index])));
    }
    return lines;
}
