#include "common.h"

static int dom_format_bonus(const char *format) {
    if (strcmp(format, "summary") == 0) return 250;
    if (strcmp(format, "guide") == 0) return 100;
    if (strcmp(format, "flashcards") == 0) return 150;
    return 0;
}

void out_init(Outcome *outcome) {
    outcome->count = 0;
    outcome->stop = false;
}

bool out_push(Outcome *outcome, const char *line) {
    if (outcome->count >= QL_MAX_LINES) return false;
    snprintf(outcome->lines[outcome->count], QL_LINE, "%s", line);
    outcome->count += 1;
    return true;
}

StatusCode dom_parse_format(const Command *command, bool required, char *out) {
    out[0] = '\0';
    if (!lex_has(command, "format")) return required ? ST_BAD_ARG : ST_OK;
    if (strcmp(lex_value(command, "format"), "summary") == 0
        || strcmp(lex_value(command, "format"), "guide") == 0
        || strcmp(lex_value(command, "format"), "flashcards") == 0) {
        strcpy(out, lex_value(command, "format"));
        return ST_OK;
    }
    return ST_BAD_ARG;
}

StatusCode dom_build(const Command *command, Entity *out) {
    StatusCode status = ST_OK;
    memset(out, 0, sizeof(*out));
    status = lex_name(command, "id", QL_MAX_ID, true, out->id);
    if (status != ST_OK) return status;
    status = lex_name(command, "title", QL_MAX_TITLE, true, out->title);
    if (status != ST_OK) return status;
    status = lex_name(command, "category", QL_MAX_CATEGORY, true, out->category);
    if (status != ST_OK) return status;
    status = lex_int(command, "level", 1, 5, true, 0, &out->level);
    if (status != ST_OK) return status;
    status = lex_int(command, "minutes", 1, 600, true, 0, &out->minutes);
    if (status != ST_OK) return status;
    status = lex_int(command, "rating", 0, 10000, true, 0, &out->rating);
    if (status != ST_OK) return status;
    return dom_parse_format(command, true, out->format);
}

StatusCode dom_merge(const Entity *entry, const Command *command, Entity *out) {
    bool touched = false;
    StatusCode status = ST_OK;
    const char *keys[] = {"title", "category", "level", "minutes", "rating", "format"};
    size_t index = 0;
    *out = *entry;
    for (index = 0; index < sizeof(keys) / sizeof(keys[0]); ++index) {
        if (lex_has(command, keys[index])) touched = true;
    }
    if (!touched) return ST_BAD_ARG;
    if (lex_has(command, "title")) {
        status = lex_name(command, "title", QL_MAX_TITLE, true, out->title);
        if (status != ST_OK) return status;
    }
    if (lex_has(command, "category")) {
        status = lex_name(command, "category", QL_MAX_CATEGORY, true, out->category);
        if (status != ST_OK) return status;
    }
    if (lex_has(command, "level")) {
        status = lex_int(command, "level", 1, 5, true, 0, &out->level);
        if (status != ST_OK) return status;
    }
    if (lex_has(command, "minutes")) {
        status = lex_int(command, "minutes", 1, 600, true, 0, &out->minutes);
        if (status != ST_OK) return status;
    }
    if (lex_has(command, "rating")) {
        status = lex_int(command, "rating", 0, 10000, true, 0, &out->rating);
        if (status != ST_OK) return status;
    }
    if (lex_has(command, "format")) {
        return dom_parse_format(command, true, out->format);
    }
    return ST_OK;
}

int64_t dom_score(const Entity *entry) {
    int64_t raw = (int64_t)entry->rating * 3 + (int64_t)entry->level * 1000
        + (int64_t)(600 - entry->minutes) * 10 + dom_format_bonus(entry->format);
    return raw / 2;
}

int dom_compare(const Entity *left, const Entity *right) {
    int64_t left_score = dom_score(left);
    int64_t right_score = dom_score(right);
    if (left_score != right_score) return left_score > right_score ? -1 : 1;
    if (left->rating != right->rating) return left->rating > right->rating ? -1 : 1;
    if (left->minutes != right->minutes) return left->minutes < right->minutes ? -1 : 1;
    if (left->level != right->level) return left->level > right->level ? -1 : 1;
    return strcmp(left->id, right->id);
}

void dom_render_item(const Entity *entry, char *buffer, size_t size) {
    snprintf(buffer, size,
             "ITEM id=%s score=%" PRId64 " title=%s category=%s level=%d minutes=%d rating=%d format=%s",
             entry->id, dom_score(entry), entry->title, entry->category,
             entry->level, entry->minutes, entry->rating, entry->format);
}
