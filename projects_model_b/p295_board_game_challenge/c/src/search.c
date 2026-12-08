#include "common.h"

const char *const QUERY_KEYS[7] =
    {"difficulty", "status", "min", "max", "sort", "order", "top"};
const int QUERY_KEY_COUNT = 7;

static bool choice_or_all(const char *text, const char *const *choices, int count, char *out) {
    if (text == NULL) return false;
    if (strcmp(text, "all") == 0) {
        strcpy(out, "all");
        return true;
    }
    return lex_decode_choice(text, choices, count, out, DIFF_LEN);
}

bool srch_build(const FieldMap *fields, Criteria *criteria) {
    memset(criteria, 0, sizeof(*criteria));
    strcpy(criteria->difficulty, "all");
    strcpy(criteria->status, "all");
    criteria->min_score = 0;
    criteria->max_score = 1000000;
    strcpy(criteria->sort, "weighted");
    strcpy(criteria->order, "desc");
    criteria->top = 20;
    const char *value = lex_get(fields, "difficulty");
    if (value != NULL && !choice_or_all(value, DIFFICULTIES, 3, criteria->difficulty)) return false;
    value = lex_get(fields, "status");
    if (value != NULL) {
        if (strcmp(value, "all") == 0) {
            strcpy(criteria->status, "all");
        } else if (!lex_decode_choice(value, STATUSES, 3, criteria->status, STATUS_LEN)) {
            return false;
        }
    }
    int64_t number = 0;
    value = lex_get(fields, "min");
    if (value != NULL && !lex_decode_int(value, 0, 1000000, &number)) return false;
    if (value != NULL) criteria->min_score = number;
    value = lex_get(fields, "max");
    if (value != NULL && !lex_decode_int(value, 0, 1000000, &number)) return false;
    if (value != NULL) criteria->max_score = number;
    if (criteria->min_score > criteria->max_score) return false;
    value = lex_get(fields, "top");
    if (value != NULL && !lex_decode_int(value, 1, 100, &number)) return false;
    if (value != NULL) criteria->top = (int)number;
    static const char *const sorts[4] = {"score", "weighted", "moves", "id"};
    value = lex_get(fields, "sort");
    if (value != NULL && !lex_decode_choice(value, sorts, 4, criteria->sort, 12)) return false;
    static const char *const orders[2] = {"asc", "desc"};
    value = lex_get(fields, "order");
    if (value != NULL && !lex_decode_choice(value, orders, 2, criteria->order, 8)) return false;
    return true;
}

bool srch_predicate(const Challenge *challenge, const Criteria *criteria) {
    if (strcmp(criteria->difficulty, "all") != 0 &&
        strcmp(challenge->difficulty, criteria->difficulty) != 0) return false;
    if (strcmp(criteria->status, "all") != 0 &&
        strcmp(challenge->status, criteria->status) != 0) return false;
    return challenge->score >= criteria->min_score && challenge->score <= criteria->max_score;
}

static int compare_text(const char *left, const char *right) {
    const int order = strcmp(left, right);
    return order < 0 ? -1 : (order > 0 ? 1 : 0);
}

static bool srch_before(const Challenge *left, const Challenge *right, const Criteria *criteria) {
    const bool descending = strcmp(criteria->order, "desc") == 0;
    if (strcmp(criteria->sort, "id") == 0) {
        const int order = compare_text(left->cid, right->cid);
        return descending ? order > 0 : order < 0;
    }
    int first_left;
    int first_right;
    if (strcmp(criteria->sort, "moves") == 0) {
        first_left = left->moves;
        first_right = right->moves;
    } else if (strcmp(criteria->sort, "score") == 0) {
        first_left = left->score;
        first_right = right->score;
    } else {
        first_left = dom_weighted(left);
        first_right = dom_weighted(right);
    }
    if (first_left != first_right) return descending ? first_left > first_right : first_left < first_right;
    if (strcmp(criteria->sort, "moves") == 0) {
        if (dom_weighted(left) != dom_weighted(right)) return dom_weighted(left) > dom_weighted(right);
    } else if (left->moves != right->moves) {
        return left->moves < right->moves;
    }
    return compare_text(left->cid, right->cid) < 0;
}

int srch_run(Registry *registry, const Criteria *criteria, Challenge **rows, int capacity) {
    int count = 0;
    for (int i = 0; i < registry->count && count < capacity; ++i) {
        if (srch_predicate(&registry->items[i], criteria)) {
            rows[count++] = &registry->items[i];
        }
    }
    for (int i = 1; i < count; ++i) {
        Challenge *key = rows[i];
        int j = i - 1;
        while (j >= 0 && srch_before(key, rows[j], criteria)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
    return count < criteria->top ? count : criteria->top;
}
