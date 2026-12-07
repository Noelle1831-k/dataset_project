#include "common.hpp"

using namespace std;
using namespace engine;

vector<Entry> engine::collect_matches(const Registry &registry, const Fields &fields) {
    auto wanted_id = parse_name(fields, "id", 24);
    auto wanted_category = parse_name(fields, "category", 20);
    auto wanted_level = parse_integer(fields, "level", 1, 5);
    auto max_minutes = parse_integer(fields, "max_minutes", 1, 600);
    auto min_rating = parse_integer(fields, "min_rating", 0, 10000);
    auto wanted_format = parse_format(fields);
    vector<Entry> selected;
    for (const Entry &entry : registry.all()) {
        if (wanted_id.has_value() && entry.id != *wanted_id) continue;
        if (wanted_category.has_value() && entry.category != *wanted_category) continue;
        if (wanted_level.has_value() && entry.level != *wanted_level) continue;
        if (max_minutes.has_value() && entry.minutes > *max_minutes) continue;
        if (min_rating.has_value() && entry.rating < *min_rating) continue;
        if (wanted_format.has_value() && entry.format != *wanted_format) continue;
        selected.push_back(entry);
    }
    sort(selected.begin(), selected.end(),
         [](const Entry &left, const Entry &right) { return compare_entries(left, right) < 0; });
    return selected;
}

Outcome engine::execute_filter(const Registry &registry, const Fields &fields) {
    vector<Entry> matches = collect_matches(registry, fields);
    Outcome outcome;
    outcome.lines.push_back("OK FILTER count=" + to_string(matches.size()));
    for (const Entry &entry : matches) outcome.lines.push_back(render_item(entry));
    return outcome;
}

Outcome engine::execute_leaderboard(const Registry &registry, const Fields &fields) {
    int top = parse_integer(fields, "top", 1, 50).value_or(5);
    auto category = parse_name(fields, "category", 20);
    vector<Entry> eligible = registry.all();
    if (category.has_value()) {
        vector<Entry> filtered;
        for (const Entry &entry : eligible) {
            if (entry.category == *category) filtered.push_back(entry);
        }
        eligible = filtered;
    }
    sort(eligible.begin(), eligible.end(),
         [](const Entry &left, const Entry &right) { return compare_entries(left, right) < 0; });
    if (eligible.size() > static_cast<size_t>(top)) {
        eligible.resize(static_cast<size_t>(top));
    }
    Outcome outcome;
    outcome.lines.push_back("OK LEADERBOARD count=" + to_string(eligible.size()));
    for (size_t index = 0; index < eligible.size(); ++index) {
        outcome.lines.push_back("RANK rank=" + to_string(index + 1)
            + " id=" + eligible[index].id
            + " score=" + to_string(quick_score(eligible[index])));
    }
    return outcome;
}
