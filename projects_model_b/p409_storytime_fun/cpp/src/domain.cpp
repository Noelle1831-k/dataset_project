#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::dom_valid_theme(const string& theme) {
    return theme == "castle" || theme == "fable" || theme == "forest"
        || theme == "ocean" || theme == "space";
}

bool engine::dom_valid_status(const string& status) {
    return status == "archived" || status == "draft" || status == "published";
}

i64 engine::dom_score(const Story& story) {
    if (story.rating_count == 0) return 0;
    return story.rating_total * 10000 / story.rating_count;
}

Story engine::dom_build_story(const string& story_id, const string& title,
                              const string& theme, i64 pages, i64 min_age,
                              i64 max_age) {
    if (!lex_valid_ident(story_id, 24) || !lex_valid_ident(title, 32)) {
        throw invalid_argument("bad identifier");
    }
    if (!dom_valid_theme(theme) || !lex_in_range(pages, 1, 200)
        || !lex_in_range(min_age, 1, 12) || !lex_in_range(max_age, 1, 12)
        || min_age > max_age) {
        throw invalid_argument("bad fields");
    }
    Story story;
    story.story_id = story_id;
    story.title = title;
    story.theme = theme;
    story.pages = pages;
    story.min_age = min_age;
    story.max_age = max_age;
    return story;
}

Story engine::dom_update_story(const Story& story, const string& field,
                               const string& raw) {
    Story copy = story;
    if (field == "title") {
        if (!lex_valid_ident(raw, 32)) throw invalid_argument("bad title");
        copy.title = raw;
    } else if (field == "theme") {
        if (!dom_valid_theme(raw)) throw invalid_argument("bad theme");
        copy.theme = raw;
    } else if (field == "status") {
        if (!dom_valid_status(raw)) throw invalid_argument("bad status");
        copy.status = raw;
    } else if (field == "pages" || field == "min_age" || field == "max_age") {
        i64 value = 0;
        const i64 low = field == "pages" ? 1 : 1;
        const i64 high = field == "pages" ? 200 : 12;
        if (!lex_parse_int(raw, value) || !lex_in_range(value, low, high)) {
            throw invalid_argument("bad number");
        }
        if (field == "pages") copy.pages = value;
        if (field == "min_age") copy.min_age = value;
        if (field == "max_age") copy.max_age = value;
        if (copy.min_age > copy.max_age) throw invalid_argument("bad age range");
    } else {
        throw invalid_argument("unknown field");
    }
    return copy;
}

Story engine::dom_add_rating(const Story& story, i64 stars) {
    if (!lex_in_range(stars, 1, 5)) throw invalid_argument("bad stars");
    Story copy = story;
    copy.rating_total += stars;
    copy.rating_count += 1;
    return copy;
}
