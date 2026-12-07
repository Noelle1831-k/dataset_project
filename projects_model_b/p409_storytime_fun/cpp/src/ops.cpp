#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const map<string, set<string>>& allowed_keys() {
    static const map<string, set<string>> allowed = {
        {"REGISTER", {"id", "title", "theme", "pages", "min_age", "max_age"}},
        {"UPDATE", {"id", "field", "value"}},
        {"REMOVE", {"id"}},
        {"RATE", {"id", "stars"}},
        {"ROLLBACK", {"n"}},
        {"FILTER", {"theme", "min_pages", "max_pages", "age", "status"}},
        {"LEADERBOARD", {"limit"}},
        {"REPORT", {}},
        {"INSPECT", {"id"}},
        {"EXIT", {}},
    };
    return allowed;
}

bool required(const Pairs& pairs, const string& key, string& value) {
    const string* found = lex_value(pairs, key);
    if (found == nullptr || found->empty()) return false;
    value = *found;
    return true;
}
}  // namespace

bool engine::ops_accepted_keys(const string& command, const Pairs& pairs) {
    auto it = allowed_keys().find(command);
    if (it == allowed_keys().end()) return false;
    for (const Pair& pair : pairs) {
        if (it->second.count(pair.key) == 0) return false;
    }
    return true;
}

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::register_story(const Pairs& pairs) {
    string id, title, theme, pages_raw, min_raw, max_raw;
    if (!required(pairs, "id", id) || !required(pairs, "title", title)
        || !required(pairs, "theme", theme) || !required(pairs, "pages", pages_raw)
        || !required(pairs, "min_age", min_raw) || !required(pairs, "max_age", max_raw)) {
        return {"ERR BAD_ARG"};
    }
    i64 pages = 0, min_age = 0, max_age = 0;
    if (!lex_parse_int(pages_raw, pages) || !lex_parse_int(min_raw, min_age)
        || !lex_parse_int(max_raw, max_age)) {
        return {"ERR BAD_ARG"};
    }
    Story story;
    try {
        story = dom_build_story(id, title, theme, pages, min_age, max_age);
    } catch (const invalid_argument&) {
        return {"ERR BAD_ARG"};
    }
    if (registry_.contains(id)) return {"ERR CONFLICT"};
    registry_.add(story);
    journal_.record("REGISTER", id, story, false, story);
    return {"OK REGISTER id=" + id + " total=" + to_string(registry_.active_count())};
}

vector<string> OperationEngine::update(const Pairs& pairs) {
    string id, field, raw;
    if (!required(pairs, "id", id) || !required(pairs, "field", field)
        || !required(pairs, "value", raw)) {
        return {"ERR BAD_ARG"};
    }
    Story* found = registry_.find(id);
    if (found == nullptr) return {"ERR NOT_FOUND"};
    Story before = *found;
    Story updated;
    try {
        updated = dom_update_story(before, field, raw);
    } catch (const invalid_argument&) {
        return {"ERR BAD_ARG"};
    }
    journal_.record("UPDATE", id, before, true, updated);
    registry_.add(updated);
    return {"OK UPDATE id=" + id + " field=" + field + " value=" + raw};
}

vector<string> OperationEngine::remove_story(const Pairs& pairs) {
    string id;
    if (!required(pairs, "id", id)) return {"ERR BAD_ARG"};
    Story removed;
    if (!registry_.remove(id, removed)) return {"ERR NOT_FOUND"};
    journal_.record("REMOVE", id, removed, true, Story{});
    return {"OK REMOVE id=" + id + " total=" + to_string(registry_.active_count())};
}

vector<string> OperationEngine::rate(const Pairs& pairs) {
    string id, stars_raw;
    if (!required(pairs, "id", id) || !required(pairs, "stars", stars_raw)) {
        return {"ERR BAD_ARG"};
    }
    Story* found = registry_.find(id);
    if (found == nullptr) return {"ERR NOT_FOUND"};
    i64 stars = 0;
    if (!lex_parse_int(stars_raw, stars)) return {"ERR BAD_ARG"};
    Story before = *found;
    Story updated;
    try {
        updated = dom_add_rating(before, stars);
    } catch (const invalid_argument&) {
        return {"ERR BAD_ARG"};
    }
    journal_.record("RATE", id, before, true, updated);
    registry_.add(updated);
    return {"OK RATE id=" + id + " stars=" + to_string(stars)
            + " score=" + to_string(dom_score(updated))
            + " ratings=" + to_string(updated.rating_count)};
}

vector<string> OperationEngine::rollback(const Pairs& pairs) {
    string raw;
    if (!required(pairs, "n", raw)) return {"ERR BAD_ARG"};
    i64 count = 0;
    if (!lex_parse_int(raw, count) || count < 1) return {"ERR BAD_ARG"};
    if (!journal_.undo(registry_, count)) return {"ERR EMPTY"};
    return {"OK ROLLBACK n=" + to_string(count)
            + " active=" + to_string(registry_.active_count())};
}
