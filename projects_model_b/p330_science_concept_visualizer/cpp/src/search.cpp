#include "common.hpp"

using namespace std;
using namespace engine;

static const set<string> kFilterKeys = {
    "id", "field", "mindepth", "maxdepth", "mindifficulty", "maxdifficulty",
    "sort", "limit"
};

static bool has_key(const Pairs &pairs, const string &key) {
    return pairs.find(key) != pairs.end();
}

FilterCriteria engine::build_criteria(const vector<string> &tokens) {
    Pairs pairs = parse_pairs(tokens, kFilterKeys);
    FilterCriteria criteria;
    if (has_key(pairs, "id")) criteria.id = normalize_id(pairs.at("id"));
    if (has_key(pairs, "field")) criteria.field = normalize_field(pairs.at("field"));
    struct Bound { const char *key; i64 *target; i64 lower; i64 upper; };
    Bound bounds[] = {
        {"mindepth", &criteria.min_depth, 0, 8},
        {"maxdepth", &criteria.max_depth, 0, 8},
        {"mindifficulty", &criteria.min_difficulty, 0, 100},
        {"maxdifficulty", &criteria.max_difficulty, 0, 100},
    };
    for (const Bound &bound : bounds) {
        if (!has_key(pairs, bound.key)) continue;
        i64 value = 0;
        if (!parse_range(pairs.at(bound.key), bound.lower, bound.upper, value)) {
            throw ProtocolError("BAD_ARG");
        }
        *bound.target = value;
    }
    if (criteria.min_depth > criteria.max_depth) throw ProtocolError("RANGE");
    if (criteria.min_difficulty > criteria.max_difficulty) throw ProtocolError("RANGE");
    if (has_key(pairs, "limit")) {
        i64 value = 0;
        if (!parse_range(pairs.at("limit"), 1, 100, value)) throw ProtocolError("BAD_ARG");
        criteria.limit = value;
    }
    if (has_key(pairs, "sort")) {
        string mode = lower_text(pairs.at("sort"));
        if (mode != "score" && mode != "id" && mode != "depth" && mode != "difficulty") {
            throw ProtocolError("BAD_ARG");
        }
        criteria.sort = mode;
    }
    return criteria;
}

static bool matches(const Concept &concept, const FilterCriteria &criteria) {
    if (!criteria.id.empty() && concept.concept_id != criteria.id) return false;
    if (!criteria.field.empty() && concept.field_name != criteria.field) return false;
    if (concept.depth < criteria.min_depth || concept.depth > criteria.max_depth) return false;
    if (concept.difficulty < criteria.min_difficulty) return false;
    if (concept.difficulty > criteria.max_difficulty) return false;
    return true;
}

static bool id_less(const Concept &left, const Concept &right) {
    return left.concept_id < right.concept_id;
}

static void sort_items(vector<Concept> &items, const string &mode) {
    if (mode == "score") {
        sort(items.begin(), items.end(), [](const Concept &left, const Concept &right) {
            if (left.score() != right.score()) return left.score() > right.score();
            return id_less(left, right);
        });
    } else if (mode == "id") {
        sort(items.begin(), items.end(), id_less);
    } else if (mode == "depth") {
        sort(items.begin(), items.end(), [](const Concept &left, const Concept &right) {
            if (left.depth != right.depth) return left.depth > right.depth;
            return id_less(left, right);
        });
    } else {
        sort(items.begin(), items.end(), [](const Concept &left, const Concept &right) {
            if (left.difficulty != right.difficulty) return left.difficulty < right.difficulty;
            return id_less(left, right);
        });
    }
}

FilterResult engine::filter_concepts(const Registry &registry,
                                     const vector<string> &tokens) {
    FilterCriteria criteria = build_criteria(tokens);
    FilterResult result;
    for (const Concept &item : registry.all_items()) {
        if (matches(item, criteria)) result.visible.push_back(item);
    }
    result.total = result.visible.size();
    sort_items(result.visible, criteria.sort);
    if (static_cast<size_t>(criteria.limit) < result.visible.size()) {
        result.visible.resize(static_cast<size_t>(criteria.limit));
    }
    return result;
}

vector<Concept> engine::leaderboard(const Registry &registry,
                                    const vector<string> &tokens) {
    if (tokens.size() != 2) throw ProtocolError("ARGS");
    i64 limit = 0;
    if (!parse_range(tokens[1], 1, 100, limit)) throw ProtocolError("BAD_ARG");
    vector<Concept> ordered = registry.all_items();
    sort_items(ordered, "score");
    if (static_cast<size_t>(limit) < ordered.size()) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}
