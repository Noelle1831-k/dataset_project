#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const i64 kCostMax = 10000000;
const i64 kDurationMax = 100000;
const vector<string> kSorts = {"cost", "rating", "duration", "revenue", "id"};
const vector<string> kOrders = {"asc", "desc"};
const vector<string> kFilterKeys = {"theme", "min_cost", "max_cost", "min_duration",
                                    "max_duration", "sort", "order", "limit"};

}  // namespace

FilterQuery parse_filter(const FieldMap &values) {
    for (const auto &entry : values.entries) {
        if (find(kFilterKeys.begin(), kFilterKeys.end(), entry.first) == kFilterKeys.end()) {
            throw Fault("EXTRA_ARG");
        }
    }
    FilterQuery query;
    query.max_cost = kCostMax;
    query.max_duration = kDurationMax;
    if (values.has("theme")) {
        query.theme = parse_choice(values.get("theme"), {"adventure", "culture", "cuisine", "nature", "wellness"}, "BAD_THEME");
        query.has_theme = true;
    }
    if (values.has("min_cost")) {
        query.min_cost = parse_range(values.get("min_cost"), 0, kCostMax);
    }
    if (values.has("max_cost")) {
        query.max_cost = parse_range(values.get("max_cost"), 0, kCostMax);
    }
    if (values.has("min_duration")) {
        query.min_duration = parse_range(values.get("min_duration"), 0, kDurationMax);
    }
    if (values.has("max_duration")) {
        query.max_duration = parse_range(values.get("max_duration"), 0, kDurationMax);
    }
    if (values.has("sort")) {
        query.sort_key = parse_choice(values.get("sort"), kSorts, "BAD_FIELD");
    }
    if (values.has("order")) {
        query.order = parse_choice(values.get("order"), kOrders, "BAD_FIELD");
    }
    if (values.has("limit")) {
        query.limit = parse_range(values.get("limit"), 1, 100);
    }
    if (query.min_cost > query.max_cost) {
        throw Fault("RANGE");
    }
    if (query.min_duration > query.max_duration) {
        throw Fault("RANGE");
    }
    return query;
}

namespace {

bool matches(const Experience &exp, const FilterQuery &query) {
    if (query.has_theme && exp.theme != query.theme) {
        return false;
    }
    if (exp.cost < query.min_cost || exp.cost > query.max_cost) {
        return false;
    }
    if (exp.duration < query.min_duration || exp.duration > query.max_duration) {
        return false;
    }
    return true;
}

i64 primary_value(const Experience &exp, const string &sort_key) {
    if (sort_key == "cost") {
        return exp.cost;
    }
    if (sort_key == "rating") {
        return exp.rating_bp();
    }
    if (sort_key == "duration") {
        return exp.duration;
    }
    if (sort_key == "revenue") {
        return exp.revenue;
    }
    return 0;
}

}  // namespace

vector<string> render_filter(const vector<Experience> &entries, const FieldMap &values) {
    FilterQuery query = parse_filter(values);
    vector<Experience> hits;
    for (const auto &exp : entries) {
        if (matches(exp, query)) {
            hits.push_back(exp);
        }
    }
    if (query.sort_key == "id") {
        bool descending = query.order == "desc";
        sort(hits.begin(), hits.end(), [descending](const Experience &left, const Experience &right) {
            return descending ? left.ident > right.ident : left.ident < right.ident;
        });
    } else {
        i64 direction = query.order == "desc" ? -1 : 1;
        sort(hits.begin(), hits.end(), [&query, direction](const Experience &left, const Experience &right) {
            i64 left_key = direction * primary_value(left, query.sort_key);
            i64 right_key = direction * primary_value(right, query.sort_key);
            if (left_key != right_key) {
                return left_key < right_key;
            }
            return left.ident < right.ident;
        });
    }
    vector<string> lines;
    lines.push_back("RESULT count=" + to_string(hits.size()));
    size_t written = 0;
    for (const auto &exp : hits) {
        if (static_cast<i64>(written) >= query.limit) {
            break;
        }
        lines.push_back("ROW id=" + exp.ident + " theme=" + exp.theme +
                        " duration=" + to_string(exp.duration) + " cost=" + to_string(exp.cost) +
                        " rating_bp=" + to_string(exp.rating_bp()) + " slots=" + to_string(exp.slots) +
                        " revenue=" + to_string(exp.revenue));
        written += 1;
    }
    return lines;
}

vector<string> render_leaderboard(const vector<Experience> &entries, const FieldMap &values) {
    for (const auto &entry : values.entries) {
        if (entry.first != "k" && entry.first != "theme") {
            throw Fault("EXTRA_ARG");
        }
    }
    if (!values.has("k")) {
        throw Fault("BAD_FIELD");
    }
    i64 top = parse_range(values.get("k"), 1, 50);
    bool themed = values.has("theme");
    string theme;
    if (themed) {
        theme = parse_choice(values.get("theme"), {"adventure", "culture", "cuisine", "nature", "wellness"}, "BAD_THEME");
    }
    vector<Experience> hits;
    for (const auto &exp : entries) {
        if (!themed || exp.theme == theme) {
            hits.push_back(exp);
        }
    }
    if (hits.empty()) {
        throw Fault("EMPTY");
    }
    sort(hits.begin(), hits.end(), [](const Experience &left, const Experience &right) {
        i64 left_rating = left.rating_bp();
        i64 right_rating = right.rating_bp();
        if (left_rating != right_rating) {
            return left_rating > right_rating;
        }
        if (left.rating_count != right.rating_count) {
            return left.rating_count > right.rating_count;
        }
        return left.ident < right.ident;
    });
    vector<string> lines;
    size_t position = 0;
    while (static_cast<i64>(position) < top && position < hits.size()) {
        const Experience &exp = hits[position];
        lines.push_back("RANK " + to_string(position + 1) + " " + exp.ident +
                        " rating_bp=" + to_string(exp.rating_bp()) +
                        " reviews=" + to_string(exp.rating_count));
        position += 1;
    }
    return lines;
}

}  // namespace engine
