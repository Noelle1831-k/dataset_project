#include "common.h"

static ErrorCode srch_split(const char *token, char *key, char *value) {
    const char *equals = strchr(token, '=');
    if (equals == NULL || equals == token) {
        return EC_SYNTAX;
    }
    if (strchr(equals + 1, '=') != NULL) {
        return EC_SYNTAX;
    }
    size_t key_length = (size_t)(equals - token);
    size_t value_length = strlen(equals + 1);
    if (key_length >= 32 || value_length >= 32) {
        return EC_SYNTAX;
    }
    memcpy(key, token, key_length);
    key[key_length] = '\0';
    memcpy(value, equals + 1, value_length + 1);
    return EC_NONE;
}

static bool srch_sort_key(const char *value) {
    return strcmp(value, "id") == 0 || strcmp(value, "area") == 0 ||
           strcmp(value, "x") == 0 || strcmp(value, "y") == 0;
}

ErrorCode srch_parse(const TokenList *tokens, FilterSpec *spec) {
    spec->min_w = -1;
    spec->max_w = -1;
    spec->rotation = -1;
    spec->border_min = -1;
    spec->border_max = -1;
    spec->limit = 0;
    snprintf(spec->sort, SORT_CAP, "%s", "id");
    char seen[MAX_TOKENS][32];
    int seen_count = 0;
    for (int index = 2; index < tokens->count; index++) {
        char key[32];
        char value[32];
        ErrorCode status = srch_split(tokens->items[index], key, value);
        if (status != EC_NONE) {
            return status;
        }
        for (int prior = 0; prior < seen_count; prior++) {
            if (strcmp(seen[prior], key) == 0) {
                return EC_ARG;
            }
        }
        snprintf(seen[seen_count], 32, "%s", key);
        seen_count++;
        if (strcmp(key, "sort") == 0) {
            if (!srch_sort_key(value)) {
                return EC_ARG;
            }
            snprintf(spec->sort, SORT_CAP, "%s", value);
        } else if (strcmp(key, "min_w") == 0 || strcmp(key, "max_w") == 0) {
            int number = 0;
            status = lex_uint(value, MAX_SIDE, &number);
            if (status != EC_NONE) {
                return status;
            }
            if (strcmp(key, "min_w") == 0) {
                spec->min_w = number;
            } else {
                spec->max_w = number;
            }
        } else if (strcmp(key, "rot") == 0) {
            int number = 0;
            status = lex_uint(value, 270, &number);
            if (status != EC_NONE) {
                return status;
            }
            status = dom_rotation(number);
            if (status != EC_NONE) {
                return status;
            }
            spec->rotation = number;
        } else if (strcmp(key, "border_min") == 0 || strcmp(key, "border_max") == 0) {
            int number = 0;
            status = lex_uint(value, MAX_BORDER, &number);
            if (status != EC_NONE) {
                return status;
            }
            if (strcmp(key, "border_min") == 0) {
                spec->border_min = number;
            } else {
                spec->border_max = number;
            }
        } else if (strcmp(key, "limit") == 0) {
            int number = 0;
            status = lex_uint(value, MAX_STEPS, &number);
            if (status != EC_NONE) {
                return status;
            }
            spec->limit = number;
        } else {
            return EC_ARG;
        }
    }
    if (spec->min_w >= 0 && spec->max_w >= 0 && spec->min_w > spec->max_w) {
        return EC_ARG;
    }
    if (spec->border_min >= 0 && spec->border_max >= 0 &&
        spec->border_min > spec->border_max) {
        return EC_ARG;
    }
    return EC_NONE;
}

bool srch_matches(const Placement *placement, const FilterSpec *spec) {
    if (spec->min_w >= 0 && placement->w < spec->min_w) {
        return false;
    }
    if (spec->max_w >= 0 && placement->w > spec->max_w) {
        return false;
    }
    if (spec->rotation >= 0 && placement->rotation != spec->rotation) {
        return false;
    }
    if (spec->border_min >= 0 && placement->border < spec->border_min) {
        return false;
    }
    if (spec->border_max >= 0 && placement->border > spec->border_max) {
        return false;
    }
    return true;
}

static int srch_compare(const Placement *left, const Placement *right,
                        const FilterSpec *spec) {
    if (strcmp(spec->sort, "area") == 0) {
        i64 left_area = (i64)left->w * left->h;
        i64 right_area = (i64)right->w * right->h;
        if (left_area != right_area) {
            return left_area > right_area ? -1 : 1;
        }
    }
    if (strcmp(spec->sort, "x") == 0 || strcmp(spec->sort, "area") == 0) {
        if (left->x != right->x) {
            return left->x < right->x ? -1 : 1;
        }
        if (left->y != right->y) {
            return left->y < right->y ? -1 : 1;
        }
        return strcmp(left->image_id, right->image_id);
    }
    if (strcmp(spec->sort, "y") == 0) {
        if (left->y != right->y) {
            return left->y < right->y ? -1 : 1;
        }
        if (left->x != right->x) {
            return left->x < right->x ? -1 : 1;
        }
        return strcmp(left->image_id, right->image_id);
    }
    return strcmp(left->image_id, right->image_id);
}

ErrorCode srch_select(const Canvas *canvas, const FilterSpec *spec,
                      const Placement ***out, int *count) {
    const Placement **chosen = NULL;
    if (canvas->count > 0) {
        chosen = (const Placement **)malloc((size_t)canvas->count * sizeof(*chosen));
        if (chosen == NULL) {
            return EC_STATE;
        }
    }
    int chosen_count = 0;
    for (int index = 0; index < canvas->count; index++) {
        const Placement *placement = &canvas->placements[index];
        if (srch_matches(placement, spec)) {
            chosen[chosen_count++] = placement;
        }
    }
    for (int index = 1; index < chosen_count; index++) {
        const Placement *key = chosen[index];
        int position = index - 1;
        while (position >= 0 && srch_compare(chosen[position], key, spec) > 0) {
            chosen[position + 1] = chosen[position];
            position--;
        }
        chosen[position + 1] = key;
    }
    if (spec->limit > 0 && chosen_count > spec->limit) {
        chosen_count = spec->limit;
    }
    *out = chosen;
    *count = chosen_count;
    return EC_NONE;
}
