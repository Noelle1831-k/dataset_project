#include "common.h"

typedef struct {
    bool has_template;
    char template_id[MAX_ID];
    bool has_effect;
    char effect[MAX_EFFECT];
    int64_t min_w;
    int64_t max_w;
    int64_t min_area;
    int64_t max_area;
    int sort_mode;
    int64_t limit;
} FilterRule;

static int compare_text(const char *left, const char *right) {
    int result = strcmp(left, right);
    return result < 0 ? -1 : (result > 0 ? 1 : 0);
}

static bool photo_less(const Photo *left, const Photo *right, int mode) {
    int compare = 0;
    if (mode == 0) {
        int64_t a = dom_photo_area(left);
        int64_t b = dom_photo_area(right);
        if (a != b) return a > b;
    } else if (mode == 1) {
        if (left->w != right->w) return left->w > right->w;
    } else if (mode == 2) {
        if (left->h != right->h) return left->h > right->h;
    } else if (mode == 3) {
        if (left->slot != right->slot) return left->slot < right->slot;
    } else {
        compare = compare_text(left->id, right->id);
        if (compare != 0) return compare < 0;
    }
    compare = compare_text(left->template_id, right->template_id);
    if (compare != 0) return compare < 0;
    if (left->slot != right->slot) return left->slot < right->slot;
    return strcmp(left->id, right->id) < 0;
}

static StatusCode parse_filter(const Command *command, FilterRule *rule) {
    const char *value = NULL;
    StatusCode status = lex_require(command, NULL,
        "template,effect,min_w,max_w,min_area,max_area,sort,limit");
    if (status != ST_OK) return status;
    memset(rule, 0, sizeof(*rule));
    rule->min_w = 0;
    rule->max_w = 10000;
    rule->min_area = 0;
    rule->max_area = INT64_C(100000000);
    rule->sort_mode = 0;
    rule->limit = 20;
    if (lex_has(command, "template")) {
        value = lex_get(command, "template");
        status = lex_ident(value);
        if (status != ST_OK) return status;
        rule->has_template = true;
        strcpy(rule->template_id, value);
    }
    if (lex_has(command, "effect")) {
        value = lex_get(command, "effect");
        strncpy(rule->effect, value, sizeof(rule->effect) - 1);
        rule->effect[sizeof(rule->effect) - 1] = '\0';
        for (size_t index = 0; rule->effect[index] != '\0'; ++index) {
            rule->effect[index] = (char)tolower((unsigned char)rule->effect[index]);
        }
        if (!dom_effect_valid(rule->effect)) return ST_BAD_ARG;
        rule->has_effect = true;
    }
    if (lex_has(command, "min_w") &&
        lex_int(lex_get(command, "min_w"), 0, 10000, &rule->min_w) != ST_OK) {
        return ST_RANGE;
    }
    if (lex_has(command, "max_w") &&
        lex_int(lex_get(command, "max_w"), 0, 10000, &rule->max_w) != ST_OK) {
        return ST_RANGE;
    }
    if (lex_has(command, "min_area") &&
        lex_int(lex_get(command, "min_area"), 0, INT64_C(100000000), &rule->min_area) != ST_OK) {
        return ST_RANGE;
    }
    if (lex_has(command, "max_area") &&
        lex_int(lex_get(command, "max_area"), 0, INT64_C(100000000), &rule->max_area) != ST_OK) {
        return ST_RANGE;
    }
    if (rule->min_w > rule->max_w || rule->min_area > rule->max_area) {
        return ST_BAD_ARG;
    }
    if (lex_has(command, "sort")) {
        value = lex_get(command, "sort");
        if (strcmp(value, "area") == 0) rule->sort_mode = 0;
        else if (strcmp(value, "width") == 0) rule->sort_mode = 1;
        else if (strcmp(value, "height") == 0) rule->sort_mode = 2;
        else if (strcmp(value, "slot") == 0) rule->sort_mode = 3;
        else if (strcmp(value, "id") == 0) rule->sort_mode = 4;
        else return ST_BAD_ARG;
    }
    if (lex_has(command, "limit") &&
        lex_int(lex_get(command, "limit"), 1, 100, &rule->limit) != ST_OK) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode srch_select(const Registry *registry, const Command *command,
                       Photo **selected, size_t *count) {
    FilterRule rule;
    Photo *result = NULL;
    size_t matched = 0;
    StatusCode status = parse_filter(command, &rule);
    if (status != ST_OK) return status;
    result = (Photo *)malloc((registry->photo_count > 0 ? registry->photo_count : 1)
                             * sizeof(Photo));
    if (result == NULL) return ST_RANGE;
    for (size_t index = 0; index < registry->photo_count; ++index) {
        const Photo *photo = &registry->photos[index];
        int64_t area = dom_photo_area(photo);
        if (rule.has_template && strcmp(photo->template_id, rule.template_id) != 0) {
            continue;
        }
        if (rule.has_effect && strcmp(photo->effect, rule.effect) != 0) {
            continue;
        }
        if (photo->w < rule.min_w || photo->w > rule.max_w ||
            area < rule.min_area || area > rule.max_area) {
            continue;
        }
        result[matched] = *photo;
        matched += 1;
    }
    for (size_t index = 1; index < matched; ++index) {
        Photo key = result[index];
        size_t position = index;
        while (position > 0 && photo_less(&key, &result[position - 1], rule.sort_mode)) {
            result[position] = result[position - 1];
            position -= 1;
        }
        result[position] = key;
    }
    if ((int64_t)matched > rule.limit) {
        matched = (size_t)rule.limit;
    }
    *selected = result;
    *count = matched;
    return ST_OK;
}

StatusCode srch_render(const Photo *photo, char *output, size_t cap) {
    char frame[MAX_VALUE];
    dom_frame_text(photo, frame, sizeof(frame));
    snprintf(output, cap,
             "PHOTO id=%s template=%s slot=%" PRId64 " frame=%s border=%" PRId64
             " effect=%s area=%" PRId64,
             photo->id, photo->template_id, photo->slot, frame, photo->border,
             photo->effect, dom_photo_area(photo));
    return ST_OK;
}
