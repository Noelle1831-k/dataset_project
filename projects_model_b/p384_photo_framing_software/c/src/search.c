#include "common.h"

static bool frame_before(const Frame *left, const Frame *right, const char *key) {
    if (strcmp(key, "id") == 0) {
        return strcmp(left->id, right->id) < 0;
    }
    if (strcmp(key, "width") == 0) {
        if (left->width != right->width) {
            return left->width > right->width;
        }
        return strcmp(left->id, right->id) < 0;
    }
    if (strcmp(key, "border") == 0) {
        if (left->border != right->border) {
            return left->border > right->border;
        }
        return strcmp(left->id, right->id) < 0;
    }
    if (dom_score(left) != dom_score(right)) {
        return dom_score(left) > dom_score(right);
    }
    if (left->width != right->width) {
        return left->width > right->width;
    }
    return strcmp(left->id, right->id) < 0;
}

static void sort_views(Frame *frames, int count, const char *key) {
    for (int index = 1; index < count; index++) {
        Frame held = frames[index];
        int cursor = index;
        while (cursor > 0 && frame_before(&held, &frames[cursor - 1], key)) {
            frames[cursor] = frames[cursor - 1];
            cursor--;
        }
        frames[cursor] = held;
    }
}

bool srch_parse_clauses(char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX], int count,
                        FilterClauses *clauses, CliError *err) {
    memset(clauses, 0, sizeof(*clauses));
    clauses->min_width = 0;
    clauses->max_width = 2000;
    clauses->min_score = 0;
    clauses->max_score = 100000;
    snprintf(clauses->sort_key, sizeof(clauses->sort_key), "score");
    char seen[10][24];
    int seen_count = 0;
    for (int pos = 0; pos < count; pos++) {
        char *at = strchr(tokens[pos], '=');
        if (at == NULL || at == tokens[pos] || at[1] == '\0') {
            cli_set_error(err, ST_BAD_ARG, "SYNTAX");
            return false;
        }
        char key[24];
        snprintf(key, sizeof(key), "%.*s", (int)(at - tokens[pos]), tokens[pos]);
        for (int prior = 0; prior < seen_count; prior++) {
            if (strcmp(seen[prior], key) == 0) {
                cli_set_error(err, ST_BAD_ARG, "SYNTAX");
                return false;
            }
        }
        if (seen_count == 10) {
            cli_set_error(err, ST_BAD_ARG, "SYNTAX");
            return false;
        }
        snprintf(seen[seen_count], sizeof(seen[seen_count]), "%s", key);
        seen_count++;
        const char *value = at + 1;
        int choice = 0;
        if (strcmp(key, "style") == 0) {
            if (!lex_lower_choice(value, DOM_STYLES, 3, &choice, err)) {
                return false;
            }
            clauses->style = (StyleId)choice;
            clauses->has_style = true;
        } else if (strcmp(key, "effect") == 0) {
            if (!lex_lower_choice(value, DOM_EFFECTS, 3, &choice, err)) {
                return false;
            }
            clauses->effect = (EffectId)choice;
            clauses->has_effect = true;
        } else if (strcmp(key, "sort") == 0) {
            const char *const keys[4] = {"score", "width", "border", "id"};
            if (!lex_lower_choice(value, keys, 4, &choice, err)) {
                return false;
            }
            snprintf(clauses->sort_key, sizeof(clauses->sort_key), "%s", keys[choice]);
        } else if (strcmp(key, "min_width") == 0) {
            i64 parsed = 0;
            if (!lex_parse_int(value, 0, 2000, &parsed, err)) {
                return false;
            }
            clauses->min_width = (int)parsed;
            clauses->has_min_width = true;
        } else if (strcmp(key, "max_width") == 0) {
            i64 parsed = 0;
            if (!lex_parse_int(value, 0, 2000, &parsed, err)) {
                return false;
            }
            clauses->max_width = (int)parsed;
            clauses->has_max_width = true;
        } else if (strcmp(key, "min_score") == 0) {
            if (!lex_parse_int(value, 0, 100000, &clauses->min_score, err)) {
                return false;
            }
            clauses->has_min_score = true;
        } else if (strcmp(key, "max_score") == 0) {
            if (!lex_parse_int(value, 0, 100000, &clauses->max_score, err)) {
                return false;
            }
            clauses->has_max_score = true;
        } else if (strcmp(key, "limit") == 0) {
            i64 parsed = 0;
            if (!lex_parse_int(value, 1, 1000, &parsed, err)) {
                return false;
            }
            clauses->limit = (int)parsed;
            clauses->has_limit = true;
        } else {
            cli_set_error(err, ST_BAD_ARG, "ARG");
            return false;
        }
    }
    return true;
}

static bool matches(const Frame *frame, const FilterClauses *clauses) {
    if (clauses->has_style && frame->style != clauses->style) {
        return false;
    }
    if (clauses->has_effect && frame->effect != clauses->effect) {
        return false;
    }
    if (frame->width < clauses->min_width || frame->width > clauses->max_width) {
        return false;
    }
    const i64 score = dom_score(frame);
    return score >= clauses->min_score && score <= clauses->max_score;
}

bool srch_filter(Registry *reg, const FilterClauses *clauses,
                 char *out, size_t cap, CliError *err) {
    if (clauses->min_width > clauses->max_width ||
        clauses->min_score > clauses->max_score) {
        cli_set_error(err, ST_BAD_ARG, "ARG");
        return false;
    }
    Frame view[REG_CAP];
    reg_view(reg, view);
    Frame chosen[REG_CAP];
    int chosen_count = 0;
    for (int index = 0; index < reg->count; index++) {
        if (matches(&view[index], clauses)) {
            chosen[chosen_count++] = view[index];
        }
    }
    sort_views(chosen, chosen_count, clauses->sort_key);
    if (clauses->has_limit && chosen_count > clauses->limit) {
        chosen_count = clauses->limit;
    }
    size_t used = (size_t)snprintf(out, cap, "FILTER count=%d", chosen_count);
    for (int index = 0; index < chosen_count && used < cap; index++) {
        char row[256];
        dom_row(&chosen[index], row, sizeof(row));
        const int written = snprintf(out + used, cap - used, "\n%s", row);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
    }
    return true;
}

bool srch_leaderboard(Registry *reg, int limit, char *out, size_t cap, CliError *err) {
    (void)err;
    Frame view[REG_CAP];
    reg_view(reg, view);
    sort_views(view, reg->count, "score");
    const int shown = reg->count < limit ? reg->count : limit;
    size_t used = (size_t)snprintf(out, cap, "LEADERBOARD count=%d", shown);
    for (int index = 0; index < shown && used < cap; index++) {
        const int written = snprintf(out + used, cap - used,
            "\n%d %s score=%" PRId64 " width=%d", index + 1, view[index].id,
            dom_score(&view[index]), view[index].width);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
    }
    return true;
}
