#include "common.h"

static bool in_styles(const char *value) {
    return strcmp(value, "CLEAN") == 0 || strcmp(value, "BOLD") == 0
        || strcmp(value, "VIVID") == 0;
}

static bool in_filters(const char *value) {
    return strcmp(value, "NONE") == 0 || strcmp(value, "WARM") == 0
        || strcmp(value, "COOL") == 0 || strcmp(value, "MONO") == 0;
}

static void write_line(char *out, size_t cap, const char *text) {
    snprintf(out, cap, "%s", text);
}

StatusCode ops_create(Registry *reg, const TokenRow *args, int n,
                      char *out, size_t cap) {
    int64_t width;
    int64_t height;
    char style[8] = "CLEAN";
    char filter_name[8] = "NONE";
    bool seen_style = false;
    bool seen_filter = false;
    int i;
    Entity entity;
    if (n < 4 || n > 6) {
        return ST_SYNTAX;
    }
    if (!lex_valid_identifier(args[0]) || !lex_valid_title(args[3])) {
        return ST_BAD_ARG;
    }
    if (!lex_parse_int(args[1], &width) || !lex_parse_int(args[2], &height)
        || !lex_in_range(width, DIM_MIN, DIM_MAX)
        || !lex_in_range(height, DIM_MIN, DIM_MAX)) {
        return ST_BAD_ARG;
    }
    for (i = 4; i < n; i++) {
        KeyValue pair = lex_parse_key_value(args[i]);
        if (!pair.ok) {
            return ST_BAD_ARG;
        }
        if (strcmp(pair.key, "style") == 0) {
            if (seen_style || !in_styles(pair.value)) return ST_BAD_ARG;
            seen_style = true;
            snprintf(style, sizeof(style), "%s", pair.value);
        } else if (strcmp(pair.key, "filter") == 0) {
            if (seen_filter || !in_filters(pair.value)) return ST_BAD_ARG;
            seen_filter = true;
            snprintf(filter_name, sizeof(filter_name), "%s", pair.value);
        } else {
            return ST_BAD_ARG;
        }
    }
    if (reg_has(reg, args[0])) {
        return ST_EXISTS;
    }
    if (reg_count(reg) >= MAX_ENTITIES) {
        return ST_LIMIT;
    }
    entity = dom_build_entity(args[0], (int)width, (int)height,
        args[3], style, filter_name);
    if (!reg_add(reg, &entity)) {
        return ST_LIMIT;
    }
    snprintf(out, cap, "OK CREATE id=%s revision=1", args[0]);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, const TokenRow *args, int n,
                      char *out, size_t cap) {
    Entity *current;
    bool seen_width = false;
    bool seen_height = false;
    bool seen_title = false;
    bool seen_style = false;
    bool seen_filter = false;
    int64_t new_width = 0;
    int64_t new_height = 0;
    char new_title[25];
    char new_style[8];
    char new_filter[8];
    int i;
    if (n < 2) {
        return ST_SYNTAX;
    }
    if (!lex_valid_identifier(args[0])) {
        return ST_BAD_ARG;
    }
    current = reg_find(reg, args[0]);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    for (i = 1; i < n; i++) {
        KeyValue pair = lex_parse_key_value(args[i]);
        if (!pair.ok) {
            return ST_BAD_ARG;
        }
        if (strcmp(pair.key, "width") == 0) {
            if (seen_width || !lex_parse_int(pair.value, &new_width)
                || !lex_in_range(new_width, DIM_MIN, DIM_MAX)) {
                return ST_BAD_ARG;
            }
            seen_width = true;
        } else if (strcmp(pair.key, "height") == 0) {
            if (seen_height || !lex_parse_int(pair.value, &new_height)
                || !lex_in_range(new_height, DIM_MIN, DIM_MAX)) {
                return ST_BAD_ARG;
            }
            seen_height = true;
        } else if (strcmp(pair.key, "title") == 0) {
            if (seen_title || !lex_valid_title(pair.value)) return ST_BAD_ARG;
            seen_title = true;
            snprintf(new_title, sizeof(new_title), "%s", pair.value);
        } else if (strcmp(pair.key, "style") == 0) {
            if (seen_style || !in_styles(pair.value)) return ST_BAD_ARG;
            seen_style = true;
            snprintf(new_style, sizeof(new_style), "%s", pair.value);
        } else if (strcmp(pair.key, "filter") == 0) {
            if (seen_filter || !in_filters(pair.value)) return ST_BAD_ARG;
            seen_filter = true;
            snprintf(new_filter, sizeof(new_filter), "%s", pair.value);
        } else {
            return ST_BAD_ARG;
        }
    }
    if (seen_width) current->width = (int)new_width;
    if (seen_height) current->height = (int)new_height;
    if (seen_title) snprintf(current->title, sizeof(current->title), "%s", new_title);
    if (seen_style) snprintf(current->style, sizeof(current->style), "%s", new_style);
    if (seen_filter) snprintf(current->filter_name, sizeof(current->filter_name), "%s", new_filter);
    snprintf(current->state, sizeof(current->state), "DRAFT");
    current->score = 0;
    current->checksum = 0;
    current->revision += 1;
    snprintf(out, cap, "OK UPDATE id=%s revision=%d", args[0], current->revision);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, const TokenRow *args, int n,
                      char *out, size_t cap) {
    if (n != 1) {
        return ST_SYNTAX;
    }
    if (!lex_valid_identifier(args[0])) {
        return ST_BAD_ARG;
    }
    if (!reg_has(reg, args[0])) {
        return ST_NOT_FOUND;
    }
    reg_remove(reg, args[0]);
    write_line(out, cap, "OK REMOVE");
    snprintf(out, cap, "OK REMOVE id=%s", args[0]);
    return ST_OK;
}

StatusCode ops_render(Registry *reg, const TokenRow *args, int n,
                      char *out, size_t cap) {
    Entity *current;
    if (n != 1) {
        return ST_SYNTAX;
    }
    if (!lex_valid_identifier(args[0])) {
        return ST_BAD_ARG;
    }
    current = reg_find(reg, args[0]);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    dom_apply_render(current);
    snprintf(out, cap, "OK RENDER id=%s score=%d checksum=%" PRId64 " state=READY",
        args[0], current->score, current->checksum);
    return ST_OK;
}
