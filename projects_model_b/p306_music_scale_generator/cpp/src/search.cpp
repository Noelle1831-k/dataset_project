#include "common.hpp"
using namespace std;
using namespace engine;

static optional<string> read_scale_filter(const Params &params) {
    if (!has_key(params, "scale")) {
        return nullopt;
    }
    string scale = lower_arg(params, "scale");
    intervals(scale);
    return scale;
}

static optional<int> read_root_filter(const Params &params) {
    if (!has_key(params, "root")) {
        return nullopt;
    }
    return parse_root(text_arg(params, "root"));
}

static bool rank_less(const ScaleEntity &left, const ScaleEntity &right) {
    i64 left_score = entity_score(left);
    i64 right_score = entity_score(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    return left.id < right.id;
}

vector<ScaleEntity> engine::filter_entities(const Registry &registry, const Params &params) {
    require_keys(params, {"scale", "root", "min_span", "max_span"});
    optional<string> scale = read_scale_filter(params);
    optional<int> root = read_root_filter(params);
    int low = bounded_int(params, "min_span", 0, 11, 0);
    int high = bounded_int(params, "max_span", 0, 11, 11);
    if (low > high) {
        throw CommandError("RANGE");
    }
    vector<ScaleEntity> result = scale ? registry.by_scale(*scale) : registry.all_entities();
    vector<ScaleEntity> matches;
    for (const ScaleEntity &entity : result) {
        if (root && entity.root != *root) {
            continue;
        }
        int span = entity_span(entity);
        if (span < low || span > high) {
            continue;
        }
        matches.push_back(entity);
    }
    return matches;
}

RankResult engine::rank_entities(const Registry &registry, const Params &params) {
    require_keys(params, {"scale", "root", "limit"});
    optional<string> scale = read_scale_filter(params);
    optional<int> root = read_root_filter(params);
    int limit = bounded_int(params, "limit", 1, 20, 5);
    vector<ScaleEntity> candidates = scale ? registry.by_scale(*scale) : registry.all_entities();
    RankResult result;
    result.limit = limit;
    for (const ScaleEntity &entity : candidates) {
        if (root && entity.root != *root) {
            continue;
        }
        result.matches.push_back(entity);
    }
    result.top = result.matches;
    sort(result.top.begin(), result.top.end(), rank_less);
    if (static_cast<int>(result.top.size()) > limit) {
        result.top.resize(static_cast<size_t>(limit));
    }
    return result;
}
