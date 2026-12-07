#include "common.h"

bool dom_valid_theme(const char *theme) {
    return strcmp(theme, "castle") == 0 || strcmp(theme, "fable") == 0
        || strcmp(theme, "forest") == 0 || strcmp(theme, "ocean") == 0
        || strcmp(theme, "space") == 0;
}

bool dom_valid_status(const char *status) {
    return strcmp(status, "archived") == 0 || strcmp(status, "draft") == 0
        || strcmp(status, "published") == 0;
}

int64_t dom_score(const Story *story) {
    if (story->rating_count == 0) return 0;
    return story->rating_total * 10000 / story->rating_count;
}

StatusCode dom_build_story(Story *out, const char *story_id, const char *title,
                           const char *theme, int64_t pages, int64_t min_age,
                           int64_t max_age) {
    if (!lex_valid_ident(story_id, 24) || !lex_valid_ident(title, 32)) return ST_BAD_ARG;
    if (!dom_valid_theme(theme) || !lex_in_range(pages, 1, 200)
        || !lex_in_range(min_age, 1, 12) || !lex_in_range(max_age, 1, 12)
        || min_age > max_age) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->story_id, story_id);
    strcpy(out->title, title);
    strcpy(out->theme, theme);
    out->pages = pages;
    out->min_age = min_age;
    out->max_age = max_age;
    strcpy(out->status, "draft");
    return ST_OK;
}

StatusCode dom_update_story(const Story *source, const char *field, const char *raw,
                            Story *out) {
    *out = *source;
    if (strcmp(field, "title") == 0) {
        if (!lex_valid_ident(raw, 32)) return ST_BAD_ARG;
        strcpy(out->title, raw);
    } else if (strcmp(field, "theme") == 0) {
        if (!dom_valid_theme(raw)) return ST_BAD_ARG;
        strcpy(out->theme, raw);
    } else if (strcmp(field, "status") == 0) {
        if (!dom_valid_status(raw)) return ST_BAD_ARG;
        strcpy(out->status, raw);
    } else if (strcmp(field, "pages") == 0 || strcmp(field, "min_age") == 0
               || strcmp(field, "max_age") == 0) {
        int64_t number = 0;
        int64_t high = strcmp(field, "pages") == 0 ? 200 : 12;
        if (!lex_parse_i64(raw, &number) || !lex_in_range(number, 1, high)) return ST_BAD_ARG;
        if (strcmp(field, "pages") == 0) out->pages = number;
        if (strcmp(field, "min_age") == 0) out->min_age = number;
        if (strcmp(field, "max_age") == 0) out->max_age = number;
        if (out->min_age > out->max_age) return ST_BAD_ARG;
    } else {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_add_rating(const Story *source, int64_t stars, Story *out) {
    if (!lex_in_range(stars, 1, 5)) return ST_BAD_ARG;
    *out = *source;
    out->rating_total += stars;
    out->rating_count++;
    return ST_OK;
}
