#include "common.hpp"

namespace engine {

using namespace std;

static bool id_less(const Sample &left, const Sample &right) {
    return left.id < right.id;
}

GroupSelection srch_select_group(const Registry &registry,
                                 const map<string, string> &pairs) {
    lex_ensure_keys(pairs, {}, {"group"});
    GroupSelection selection;
    if (pairs.count("group") == 0) {
        selection.label = "ALL";
        selection.items = registry.all_samples();
        return selection;
    }
    selection.label = lex_parse_identifier(pairs.at("group"), 24);
    for (const Sample &sample : registry.all_samples()) {
        if (sample.group == selection.label) selection.items.push_back(sample);
    }
    return selection;
}

vector<Sample> srch_filter(const Registry &registry,
                           const map<string, string> &pairs) {
    lex_ensure_keys(pairs, {}, {"group", "min", "max", "order", "limit"});
    i64 low = pairs.count("min") != 0
                  ? lex_parse_int(pairs.at("min"), VALUE_MIN, VALUE_MAX)
                  : VALUE_MIN;
    i64 high = pairs.count("max") != 0
                   ? lex_parse_int(pairs.at("max"), VALUE_MIN, VALUE_MAX)
                   : VALUE_MAX;
    if (low > high) fail(Status::BadArg);
    string order = lex_choice(pairs, "order",
                              {"value_asc", "value_desc", "score_asc", "score_desc", "id_asc"},
                              "id_asc");
    i64 limit = pairs.count("limit") != 0 ? lex_parse_int(pairs.at("limit"), 0, 1000) : 1000;
    string group = "";
    bool restricted = pairs.count("group") != 0;
    if (restricted) group = lex_parse_identifier(pairs.at("group"), 24);

    vector<Sample> selected;
    for (const Sample &sample : registry.all_samples()) {
        if (restricted && sample.group != group) continue;
        if (sample.value < low || sample.value > high) continue;
        selected.push_back(sample);
    }
    sort(selected.begin(), selected.end(), [&](const Sample &left, const Sample &right) {
        i64 primary = 0;
        if (order == "value_asc") primary = left.value - right.value;
        else if (order == "value_desc") primary = right.value - left.value;
        else if (order == "score_asc") primary = left.score() - right.score();
        else if (order == "score_desc") primary = right.score() - left.score();
        if (primary != 0) return primary < 0;
        return id_less(left, right);
    });
    if (static_cast<size_t>(limit) < selected.size()) {
        selected.resize(static_cast<size_t>(limit));
    }
    return selected;
}

RankResult srch_leaderboard(const Registry &registry,
                            const map<string, string> &pairs) {
    lex_ensure_keys(pairs, {"top"}, {"group", "metric"});
    i64 top = lex_parse_int(pairs.at("top"), 1, 1000);
    string metric = lex_choice(pairs, "metric", {"score", "value", "weight"}, "score");
    string group = "";
    bool restricted = pairs.count("group") != 0;
    if (restricted) group = lex_parse_identifier(pairs.at("group"), 24);

    RankResult result;
    result.metric = metric;
    for (const Sample &sample : registry.all_samples()) {
        if (restricted && sample.group != group) continue;
        result.items.push_back(sample);
    }
    sort(result.items.begin(), result.items.end(), [&](const Sample &left, const Sample &right) {
        i64 left_value = dom_metric_value(left, metric);
        i64 right_value = dom_metric_value(right, metric);
        if (left_value != right_value) return left_value > right_value;
        return id_less(left, right);
    });
    if (static_cast<size_t>(top) < result.items.size()) {
        result.items.resize(static_cast<size_t>(top));
    }
    return result;
}

}  // namespace engine
