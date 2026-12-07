#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string>& sort_fields() {
    static const vector<string> fields = {"score", "goals", "assists", "minutes", "id", "sport"};
    return fields;
}

bool text_sort(const string& field) {
    return field == "id" || field == "sport";
}

}  // namespace

Query engine::parse_query(const Pairs& pairs, bool& ok, string& error) {
    Query query;
    ok = false;
    error.clear();
    const vector<string> allowed = {"sport", "status", "min_goals", "max_goals",
                                    "min_score", "max_score", "sort", "order", "limit"};
    string bad = reject_unknown_keys(pairs.values, allowed);
    if (!bad.empty()) {
        error = bad;
        return query;
    }
    auto status_it = pairs.values.find("status");
    if (status_it != pairs.values.end()) {
        query.status = normalize_word(status_it->second);
    }
    if (query.status != "all" && query.status != "pending" && query.status != "recorded") {
        error = "BAD_ARG";
        return query;
    }
    auto sport_it = pairs.values.find("sport");
    if (sport_it != pairs.values.end()) {
        query.sport = normalize_word(sport_it->second);
        if (!valid_word(query.sport)) {
            error = "BAD_ARG";
            return query;
        }
        query.has_sport = true;
    }
    auto sort_it = pairs.values.find("sort");
    if (sort_it != pairs.values.end()) {
        query.sort = normalize_word(sort_it->second);
    }
    if (std::find(sort_fields().begin(), sort_fields().end(), query.sort) ==
        sort_fields().end()) {
        error = "BAD_ARG";
        return query;
    }
    auto order_it = pairs.values.find("order");
    if (order_it != pairs.values.end()) {
        query.order = normalize_word(order_it->second);
    }
    if (query.order != "asc" && query.order != "desc") {
        error = "BAD_ARG";
        return query;
    }
    struct Bound {
        const char* key;
        i64 Query::*member;
        bool Query::*flag;
        i64 ceiling;
    };
    const Bound bounds[] = {
        {"min_goals", &Query::min_goals, &Query::has_min_goals, 99999},
        {"max_goals", &Query::max_goals, &Query::has_max_goals, 99999},
        {"min_score", &Query::min_score, &Query::has_min_score, 99999},
        {"max_score", &Query::max_score, &Query::has_max_score, 99999},
        {"limit", &Query::limit, nullptr, 100},
    };
    for (const Bound& bound : bounds) {
        auto found = pairs.values.find(bound.key);
        if (found == pairs.values.end()) {
            continue;
        }
        i64 value = 0;
        if (!decode_int(found->second, value)) {
            error = "BAD_INT";
            return query;
        }
        if (value < 0 || value > bound.ceiling) {
            error = "RANGE";
            return query;
        }
        query.*(bound.member) = value;
        if (bound.flag != nullptr) {
            query.*(bound.flag) = true;
        }
    }
    if (query.has_min_goals && query.has_max_goals &&
        query.min_goals > query.max_goals) {
        error = "RANGE";
        return query;
    }
    if (query.has_min_score && query.has_max_score &&
        query.min_score > query.max_score) {
        error = "RANGE";
        return query;
    }
    ok = true;
    return query;
}

bool engine::matches_query(const Match& match, const Query& query) {
    if (query.status != "all" && status_text(match) != query.status) {
        return false;
    }
    if (query.has_sport && match.sport != query.sport) {
        return false;
    }
    bool needs_metrics = query.has_min_goals || query.has_max_goals ||
                         query.has_min_score || query.has_max_score;
    if (!match.recorded) {
        return !needs_metrics;
    }
    i64 score = performance_score(match);
    if (query.has_min_goals && match.goals < query.min_goals) {
        return false;
    }
    if (query.has_max_goals && match.goals > query.max_goals) {
        return false;
    }
    if (query.has_min_score && score < query.min_score) {
        return false;
    }
    if (query.has_max_score && score > query.max_score) {
        return false;
    }
    return true;
}

int engine::compare_matches(const Match& left, const Match& right,
                            const string& field, const string& order) {
    if (text_sort(field)) {
        const string& a = field == "id" ? left.id : left.sport;
        const string& b = field == "id" ? right.id : right.sport;
        if (a != b) {
            if (order == "asc") {
                return a < b ? -1 : 1;
            }
            return a > b ? -1 : 1;
        }
    } else {
        i64 a = field_value(left, field);
        i64 b = field_value(right, field);
        if (field == "score") {
            a = left.recorded ? performance_score(left) : -1;
            b = right.recorded ? performance_score(right) : -1;
        }
        if (a != b) {
            if (order == "asc") {
                return a < b ? -1 : 1;
            }
            return a > b ? -1 : 1;
        }
    }
    i64 sa = performance_score(left);
    i64 sb = performance_score(right);
    if (sa != sb) {
        return sa > sb ? -1 : 1;
    }
    if (left.id != right.id) {
        return left.id < right.id ? -1 : 1;
    }
    return 0;
}

vector<Match> engine::select_matches(const Registry& reg, const Query& query) {
    vector<Match> rows;
    for (const Match& match : reg.all_matches()) {
        if (matches_query(match, query)) {
            rows.push_back(match);
        }
    }
    std::sort(rows.begin(), rows.end(), [&query](const Match& a, const Match& b) {
        return compare_matches(a, b, query.sort, query.order) < 0;
    });
    if (query.limit > 0 && static_cast<i64>(rows.size()) > query.limit) {
        rows.resize(static_cast<size_t>(query.limit));
    }
    return rows;
}

string engine::render_row(const Match& match) {
    return "MATCH " + match.id + " sport=" + match.sport + " status=" +
           status_text(match) + " goals=" + render_metric(match, "goals") +
           " assists=" + render_metric(match, "assists") + " minutes=" +
           render_metric(match, "minutes") + " score=" + render_score(match);
}

Result engine::run_filter(Registry& reg, Journal&, const Pairs& pairs) {
    bool ok = false;
    string error;
    Query query = parse_query(pairs, ok, error);
    if (!ok) {
        return fail(error);
    }
    vector<Match> rows = select_matches(reg, query);
    vector<string> lines;
    lines.push_back("OK FILTER count=" + std::to_string(rows.size()));
    for (const Match& match : rows) {
        lines.push_back(render_row(match));
    }
    return success(lines);
}
