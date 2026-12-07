#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::srch_parse_filter(const Pairs& pairs, Criteria& criteria) {
    criteria = Criteria{};
    const string* value = lex_value(pairs, "theme");
    if (value != nullptr) {
        if (!dom_valid_theme(*value)) return false;
        criteria.has_theme = true;
        criteria.theme = *value;
    }
    value = lex_value(pairs, "status");
    if (value != nullptr) {
        if (!dom_valid_status(*value)) return false;
        criteria.has_status = true;
        criteria.status = *value;
    }
    struct RangeKey { const char* name; bool* has; i64* target; };
    const RangeKey keys[] = {
        {"min_pages", &criteria.has_min_pages, &criteria.min_pages},
        {"max_pages", &criteria.has_max_pages, &criteria.max_pages},
        {"age", &criteria.has_age, &criteria.age},
    };
    for (const RangeKey& key : keys) {
        value = lex_value(pairs, key.name);
        if (value == nullptr) continue;
        i64 number = 0;
        if (!lex_parse_int(*value, number) || number < 0) return false;
        *key.has = true;
        *key.target = number;
    }
    return true;
}

vector<Story> engine::srch_filter(Registry& registry, const Criteria& criteria) {
    vector<Story> matches;
    for (const Story& story : registry.all_stories()) {
        if (criteria.has_theme && story.theme != criteria.theme) continue;
        if (criteria.has_status && story.status != criteria.status) continue;
        if (criteria.has_min_pages && story.pages < criteria.min_pages) continue;
        if (criteria.has_max_pages && story.pages > criteria.max_pages) continue;
        if (criteria.has_age && !(story.min_age <= criteria.age
            && criteria.age <= story.max_age)) continue;
        matches.push_back(story);
    }
    sort(matches.begin(), matches.end(), [](const Story& a, const Story& b) {
        return a.story_id < b.story_id;
    });
    return matches;
}

vector<Story> engine::srch_leaderboard(Registry& registry, i64 limit) {
    vector<Story> rated;
    for (const Story& story : registry.all_stories()) {
        if (story.rating_count > 0) rated.push_back(story);
    }
    sort(rated.begin(), rated.end(), [](const Story& a, const Story& b) {
        const i64 score_a = dom_score(a);
        const i64 score_b = dom_score(b);
        if (score_a != score_b) return score_a > score_b;
        if (a.rating_count != b.rating_count) return a.rating_count > b.rating_count;
        if (a.pages != b.pages) return a.pages > b.pages;
        return a.story_id < b.story_id;
    });
    if (limit < static_cast<i64>(rated.size())) {
        rated.resize(static_cast<size_t>(limit));
    }
    return rated;
}
