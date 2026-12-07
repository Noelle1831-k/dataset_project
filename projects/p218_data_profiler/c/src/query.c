#include "app.h"

static const char *text_value(const Record *record, const char *field) {
    if (strcmp(field, "name") == 0) {
        return record->name;
    }
    return record->city;
}

bool score_match(int score, const char *op, const char *raw) {
    bool missing = score < 0;
    if (strcmp(raw, "_") == 0) {
        if (strcmp(op, "=") == 0) {
            return missing;
        }
        if (strcmp(op, "!=") == 0) {
            return !missing;
        }
        return false;
    }
    long long target = 0;
    if (!parse_integer(raw, &target) || missing) {
        return false;
    }
    if (strcmp(op, "=") == 0) {
        return score == target;
    }
    if (strcmp(op, "!=") == 0) {
        return score != target;
    }
    if (strcmp(op, "<") == 0) {
        return score < target;
    }
    if (strcmp(op, "<=") == 0) {
        return score <= target;
    }
    if (strcmp(op, ">") == 0) {
        return score > target;
    }
    if (strcmp(op, ">=") == 0) {
        return score >= target;
    }
    return false;
}

bool text_match(const char *value, const char *op, const char *target) {
    bool missing = strcmp(value, "_") == 0;
    if (strcmp(target, "_") == 0) {
        if (strcmp(op, "=") == 0) {
            return missing;
        }
        if (strcmp(op, "!=") == 0) {
            return !missing;
        }
        return false;
    }
    if (missing) {
        return false;
    }
    if (strcmp(op, "=") == 0) {
        return strcmp(value, target) == 0;
    }
    if (strcmp(op, "!=") == 0) {
        return strcmp(value, target) != 0;
    }
    if (strcmp(op, "~") == 0) {
        return strstr(value, target) != NULL;
    }
    return false;
}

int run_query(const Store *store, const char *field, const char *op,
    const char *target, Record *out) {
    Record all[MAX_RECORDS];
    int count = store_all(store, all);
    int matches = 0;
    for (int i = 0; i < count; i += 1) {
        bool keep = false;
        if (strcmp(field, "score") == 0) {
            keep = score_match(all[i].score, op, target);
        } else {
            keep = text_match(text_value(&all[i], field), op, target);
        }
        if (keep) {
            out[matches] = all[i];
            matches += 1;
        }
    }
    return matches;
}
