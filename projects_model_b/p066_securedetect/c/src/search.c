#include "common.h"

enum PredicateKind {
    P_CATEGORY = 1,
    P_STATUS,
    P_SEVERITY,
    P_SOURCE,
    P_ALERT,
    P_MIN_SCORE,
    P_MAX_SCORE
};

typedef struct {
    int kind;
    char text[WORD_SIZE];
    int64_t number;
} Predicate;

static const char *FILTER_ALLOWED[] = {
    "field", "value", "min_score", "max_score", "status", "category", "severity"
};
static const char *LEADERBOARD_ALLOWED[] = {"n", "status", "category"};

static int compare_id(const void *left_ptr, const void *right_ptr) {
    const Threat *left = *(Threat *const *)left_ptr;
    const Threat *right = *(Threat *const *)right_ptr;
    return strcmp(left->ident, right->ident);
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const Threat *left = *(Threat *const *)left_ptr;
    const Threat *right = *(Threat *const *)right_ptr;
    int64_t left_score = dom_score(left);
    int64_t right_score = dom_score(right);
    if (left_score > right_score) {
        return -1;
    }
    if (left_score < right_score) {
        return 1;
    }
    return strcmp(left->ident, right->ident);
}

static StatusCode parse_pair(const char *field, const char *value, Predicate *out,
                             const char **err) {
    memset(out, 0, sizeof(*out));
    if (strcmp(field, "category") == 0) {
        out->kind = P_CATEGORY;
        if (lex_word(value, out->text, err) != ST_OK) {
            return ST_VALUE;
        }
        lex_upper(out->text);
    } else if (strcmp(field, "status") == 0) {
        out->kind = P_STATUS;
        if (lex_status(value, out->text, err) != ST_OK) {
            return ST_VALUE;
        }
    } else if (strcmp(field, "severity") == 0) {
        out->kind = P_SEVERITY;
        if (lex_int(value, 1, 5, &out->number, err) != ST_OK) {
            return ST_VALUE;
        }
    } else if (strcmp(field, "source") == 0) {
        out->kind = P_SOURCE;
        if (lex_word(value, out->text, err) != ST_OK) {
            return ST_VALUE;
        }
        lex_lower(out->text);
    } else if (strcmp(field, "alert") == 0) {
        out->kind = P_ALERT;
        if (lex_int(value, 0, 1, &out->number, err) != ST_OK) {
            return ST_VALUE;
        }
    } else {
        *err = "VALUE";
        return ST_VALUE;
    }
    return ST_OK;
}

static bool matches(const Threat *threat, const Predicate *predicates, int count) {
    for (int index = 0; index < count; index += 1) {
        const Predicate *predicate = &predicates[index];
        if (predicate->kind == P_CATEGORY &&
            strcmp(threat->category, predicate->text) != 0) {
            return false;
        }
        if (predicate->kind == P_STATUS && strcmp(threat->status, predicate->text) != 0) {
            return false;
        }
        if (predicate->kind == P_SEVERITY && threat->severity != predicate->number) {
            return false;
        }
        if (predicate->kind == P_SOURCE && strcmp(threat->source, predicate->text) != 0) {
            return false;
        }
        if (predicate->kind == P_ALERT && (dom_alert(threat) ? 1 : 0) != predicate->number) {
            return false;
        }
        if (predicate->kind == P_MIN_SCORE && dom_score(threat) < predicate->number) {
            return false;
        }
        if (predicate->kind == P_MAX_SCORE && dom_score(threat) > predicate->number) {
            return false;
        }
    }
    return true;
}

static StatusCode collect_sorted(const Registry *registry, Threat ***out, const char **err) {
    *out = NULL;
    if (registry->count == 0) {
        return ST_OK;
    }
    Threat **ordered = (Threat **)malloc((size_t)registry->count * sizeof(Threat *));
    if (ordered == NULL) {
        *err = "SYNTAX";
        return ST_INTERNAL;
    }
    for (int index = 0; index < registry->count; index += 1) {
        ordered[index] = (Threat *)&registry->items[index];
    }
    qsort(ordered, (size_t)registry->count, sizeof(Threat *), compare_id);
    *out = ordered;
    return ST_OK;
}

StatusCode srch_filter(const Registry *registry, const ParsedLine *line, Threat ***rows,
                       int *count, const char **err) {
    if (lex_check_args(line, FILTER_ALLOWED, 7, NULL, 0, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    bool has_field = lex_has(line, "field");
    bool has_value = lex_has(line, "value");
    if (has_field != has_value) {
        *err = "ARG_MISSING";
        return ST_BAD_ARG;
    }
    Predicate predicates[MAX_ARGS];
    int predicate_count = 0;
    if (has_field) {
        Predicate pair;
        const char *field = lex_arg(line, "field");
        if (parse_pair(field, lex_arg(line, "value"), &pair, err) != ST_OK) {
            return ST_VALUE;
        }
        if ((pair.kind == P_CATEGORY && lex_has(line, "category")) ||
            (pair.kind == P_STATUS && lex_has(line, "status")) ||
            (pair.kind == P_SEVERITY && lex_has(line, "severity"))) {
            *err = "FILTER_CONFLICT";
            return ST_FILTER_CONFLICT;
        }
        predicates[predicate_count++] = pair;
    }
    if (lex_has(line, "category")) {
        Predicate predicate;
        memset(&predicate, 0, sizeof(predicate));
        predicate.kind = P_CATEGORY;
        if (lex_word(lex_arg(line, "category"), predicate.text, err) != ST_OK) {
            return ST_VALUE;
        }
        lex_upper(predicate.text);
        predicates[predicate_count++] = predicate;
    }
    if (lex_has(line, "status")) {
        Predicate predicate;
        memset(&predicate, 0, sizeof(predicate));
        predicate.kind = P_STATUS;
        if (lex_status(lex_arg(line, "status"), predicate.text, err) != ST_OK) {
            return ST_VALUE;
        }
        predicates[predicate_count++] = predicate;
    }
    if (lex_has(line, "severity")) {
        Predicate predicate;
        memset(&predicate, 0, sizeof(predicate));
        predicate.kind = P_SEVERITY;
        if (lex_int(lex_arg(line, "severity"), 1, 5, &predicate.number, err) != ST_OK) {
            return ST_VALUE;
        }
        predicates[predicate_count++] = predicate;
    }
    if (lex_has(line, "min_score")) {
        Predicate predicate;
        memset(&predicate, 0, sizeof(predicate));
        predicate.kind = P_MIN_SCORE;
        if (lex_int(lex_arg(line, "min_score"), 0, 20000, &predicate.number, err) != ST_OK) {
            return ST_VALUE;
        }
        predicates[predicate_count++] = predicate;
    }
    if (lex_has(line, "max_score")) {
        Predicate predicate;
        memset(&predicate, 0, sizeof(predicate));
        predicate.kind = P_MAX_SCORE;
        if (lex_int(lex_arg(line, "max_score"), 0, 20000, &predicate.number, err) != ST_OK) {
            return ST_VALUE;
        }
        predicates[predicate_count++] = predicate;
    }
    int64_t low = 0;
    int64_t high = 20000;
    for (int index = 0; index < predicate_count; index += 1) {
        if (predicates[index].kind == P_MIN_SCORE) {
            low = predicates[index].number;
        }
        if (predicates[index].kind == P_MAX_SCORE) {
            high = predicates[index].number;
        }
    }
    if (low > high) {
        *err = "RANGE";
        return ST_RANGE;
    }
    Threat **ordered = NULL;
    if (collect_sorted(registry, &ordered, err) != ST_OK) {
        return ST_INTERNAL;
    }
    int matched = 0;
    for (int index = 0; index < registry->count; index += 1) {
        if (matches(ordered[index], predicates, predicate_count)) {
            ordered[matched++] = ordered[index];
        }
    }
    if (matched == 0) {
        free(ordered);
        ordered = NULL;
    }
    *rows = ordered;
    *count = matched;
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const ParsedLine *line, Threat ***rows,
                            int *count, int64_t *limit, const char **err) {
    if (lex_check_args(line, LEADERBOARD_ALLOWED, 3, (const char *[]){"n"}, 1, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_int(lex_arg(line, "n"), 1, 100, limit, err) != ST_OK) {
        return ST_VALUE;
    }
    Predicate predicates[2];
    int predicate_count = 0;
    if (lex_has(line, "status")) {
        Predicate predicate;
        memset(&predicate, 0, sizeof(predicate));
        predicate.kind = P_STATUS;
        if (lex_status(lex_arg(line, "status"), predicate.text, err) != ST_OK) {
            return ST_VALUE;
        }
        predicates[predicate_count++] = predicate;
    }
    if (lex_has(line, "category")) {
        Predicate predicate;
        memset(&predicate, 0, sizeof(predicate));
        predicate.kind = P_CATEGORY;
        if (lex_word(lex_arg(line, "category"), predicate.text, err) != ST_OK) {
            return ST_VALUE;
        }
        lex_upper(predicate.text);
        predicates[predicate_count++] = predicate;
    }
    Threat **ordered = NULL;
    if (collect_sorted(registry, &ordered, err) != ST_OK) {
        return ST_INTERNAL;
    }
    int matched = 0;
    for (int index = 0; index < registry->count; index += 1) {
        if (matches(ordered[index], predicates, predicate_count)) {
            ordered[matched++] = ordered[index];
        }
    }
    if (matched > 1) {
        qsort(ordered, (size_t)matched, sizeof(Threat *), compare_rank);
    }
    int returned = matched;
    if ((int64_t)returned > *limit) {
        returned = (int)*limit;
    }
    *rows = ordered;
    *count = returned;
    return ST_OK;
}
