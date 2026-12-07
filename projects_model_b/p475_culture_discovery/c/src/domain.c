#include "common.h"

static const char *const DOMAIN_KEYS[] = {
    "id", "region", "medium", "title", "score", "year", "tags"
};
static const char *const REQUIRED_KEYS[] = {
    "id", "region", "medium", "title", "score", "year"
};

bool dom_medium(const char *medium) {
    return strcmp(medium, "food") == 0 || strcmp(medium, "fashion") == 0 ||
           strcmp(medium, "tradition") == 0 || strcmp(medium, "music") == 0;
}

StatusCode dom_build(const FieldMap *fields, CultureItem *item) {
    if (!lex_check_keys(fields, DOMAIN_KEYS, 7)) {
        return ST_BAD_ARG;
    }
    for (int index = 0; index < 6; index++) {
        if (lex_get(fields, REQUIRED_KEYS[index]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    const char *medium = lex_get(fields, "medium");
    if (!dom_medium(medium)) {
        return ST_BAD_ARG;
    }
    CultureItem built;
    memset(&built, 0, sizeof(built));
    const char *tags = lex_get(fields, "tags");
    if (!lex_slug(lex_get(fields, "id"), 16, built.ident, sizeof(built.ident)) ||
        !lex_slug(lex_get(fields, "region"), 16, built.region, sizeof(built.region)) ||
        !lex_slug(lex_get(fields, "title"), 32, built.title, sizeof(built.title)) ||
        !lex_int(lex_get(fields, "score"), 0, 10000, &built.score) ||
        !lex_int(lex_get(fields, "year"), 1000, 2100, &built.year)) {
        return ST_BAD_ARG;
    }
    strcpy(built.medium, medium);
    if (!lex_tags(tags == NULL ? "-" : tags, built.tags, &built.tag_count)) {
        return ST_BAD_ARG;
    }
    *item = built;
    return ST_OK;
}

StatusCode dom_revise(const CultureItem *source, const FieldMap *fields, CultureItem *item) {
    if (!lex_check_keys(fields, DOMAIN_KEYS, 7) || lex_get(fields, "id") == NULL) {
        return ST_BAD_ARG;
    }
    int changed = 0;
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->keys[index], "id") != 0) {
            changed++;
        }
    }
    if (changed == 0) {
        return ST_BAD_ARG;
    }
    char ident[17];
    if (!lex_slug(lex_get(fields, "id"), 16, ident, sizeof(ident)) ||
        strcmp(ident, source->ident) != 0) {
        return ST_BAD_ARG;
    }
    CultureItem revised = *source;
    const char *value = lex_get(fields, "region");
    if (value != NULL && !lex_slug(value, 16, revised.region, sizeof(revised.region))) {
        return ST_BAD_ARG;
    }
    value = lex_get(fields, "medium");
    if (value != NULL) {
        if (!dom_medium(value)) {
            return ST_BAD_ARG;
        }
        strcpy(revised.medium, value);
    }
    value = lex_get(fields, "title");
    if (value != NULL && !lex_slug(value, 32, revised.title, sizeof(revised.title))) {
        return ST_BAD_ARG;
    }
    value = lex_get(fields, "score");
    if (value != NULL && !lex_int(value, 0, 10000, &revised.score)) {
        return ST_BAD_ARG;
    }
    value = lex_get(fields, "year");
    if (value != NULL && !lex_int(value, 1000, 2100, &revised.year)) {
        return ST_BAD_ARG;
    }
    value = lex_get(fields, "tags");
    if (value != NULL && !lex_tags(value, revised.tags, &revised.tag_count)) {
        return ST_BAD_ARG;
    }
    *item = revised;
    return ST_OK;
}

void dom_tag_text(const CultureItem *item, char *output, size_t capacity) {
    if (item->tag_count == 0) {
        snprintf(output, capacity, "-");
        return;
    }
    size_t used = 0;
    for (int index = 0; index < item->tag_count && used + 1 < capacity; index++) {
        if (index > 0) {
            output[used++] = ',';
        }
        size_t length = strlen(item->tags[index]);
        if (used + length + 1 > capacity) {
            break;
        }
        memcpy(output + used, item->tags[index], length);
        used += length;
    }
    output[used] = '\0';
}

void dom_format_item(const CultureItem *item, char *output, size_t capacity) {
    char tags[64];
    dom_tag_text(item, tags, sizeof(tags));
    snprintf(output, capacity,
             "ITEM id=%s region=%s medium=%s title=%s score=%" PRId64
             " year=%" PRId64 " tags=%s",
             item->ident, item->region, item->medium, item->title,
             item->score, item->year, tags);
}
