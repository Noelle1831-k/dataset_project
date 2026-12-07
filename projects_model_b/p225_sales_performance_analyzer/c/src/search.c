#include "common.h"

static const char *const kFilterKeys[7] = {"region", "status", "min", "max", "sort",
                                           "desc", "limit"};
static const char *const kSortChoices[4] = {"AMOUNT", "UNITS", "ID", "REP"};

static int key_allowed(const Fields *fields, const char *const *allowed, int count) {
    int index = 0;
    for (index = 0; index < fields->count; index += 1) {
        int known = 0;
        int pos = 0;
        for (pos = 0; pos < count; pos += 1) {
            if (strcmp(fields->items[index].key, allowed[pos]) == 0) {
                known = 1;
            }
        }
        if (!known) {
            return 0;
        }
    }
    return 1;
}

static int deal_before(const Criteria *criteria, const Deal *left, const Deal *right) {
    int compare = 0;
    if (criteria->sort_key == 1) {
        compare = left->amount < right->amount ? -1 : (left->amount > right->amount ? 1 : 0);
    } else if (criteria->sort_key == 2) {
        compare = left->units < right->units ? -1 : (left->units > right->units ? 1 : 0);
    } else if (criteria->sort_key == 3) {
        compare = strcmp(left->rep, right->rep);
    } else {
        compare = strcmp(left->id, right->id);
    }
    if (compare != 0) {
        return criteria->descending ? compare > 0 : compare < 0;
    }
    return strcmp(left->id, right->id) < 0;
}

static void sort_deals(const Criteria *criteria, Deal *deals, int count) {
    int index = 0;
    for (index = 1; index < count; index += 1) {
        Deal key = deals[index];
        int pos = index - 1;
        while (pos >= 0 && deal_before(criteria, &key, &deals[pos])) {
            deals[pos + 1] = deals[pos];
            pos -= 1;
        }
        deals[pos + 1] = key;
    }
}

StatusCode srch_parse(const Fields *fields, Criteria *out) {
    StatusCode status = ST_OK;
    const char *value = NULL;
    out->has_region = 0;
    out->has_status = 0;
    out->low = 0;
    out->high = 9999999;
    out->sort_key = 0;
    out->descending = 0;
    out->limit = 50;
    if (!key_allowed(fields, kFilterKeys, 7)) {
        return ST_BAD_ARG;
    }
    value = lex_value(fields, "region");
    if (value != NULL) {
        status = lex_choice(value, kRegions, 4, out->region);
        if (status != ST_OK) {
            return status;
        }
        out->has_region = 1;
    }
    value = lex_value(fields, "status");
    if (value != NULL) {
        status = lex_choice(value, kStatuses, 3, out->status);
        if (status != ST_OK) {
            return status;
        }
        out->has_status = 1;
    }
    value = lex_value(fields, "min");
    if (value != NULL) {
        status = lex_int(value, 0, 9999999, &out->low);
        if (status != ST_OK) {
            return status;
        }
    }
    value = lex_value(fields, "max");
    if (value != NULL) {
        status = lex_int(value, 0, 9999999, &out->high);
        if (status != ST_OK) {
            return status;
        }
    }
    if (out->low > out->high) {
        return ST_BAD_ARG;
    }
    value = lex_value(fields, "sort");
    if (value != NULL) {
        char choice[MAX_KEY];
        status = lex_choice(value, kSortChoices, 4, choice);
        if (status != ST_OK) {
            return status;
        }
        if (strcmp(choice, "AMOUNT") == 0) {
            out->sort_key = 1;
        } else if (strcmp(choice, "UNITS") == 0) {
            out->sort_key = 2;
        } else if (strcmp(choice, "REP") == 0) {
            out->sort_key = 3;
        } else {
            out->sort_key = 0;
        }
    }
    value = lex_value(fields, "desc");
    if (value != NULL) {
        int64_t flag = 0;
        status = lex_int(value, 0, 1, &flag);
        if (status != ST_OK) {
            return status;
        }
        out->descending = flag == 1;
    }
    value = lex_value(fields, "limit");
    if (value != NULL) {
        int64_t limit = 0;
        status = lex_int(value, 1, 50, &limit);
        if (status != ST_OK) {
            return status;
        }
        out->limit = (int)limit;
    }
    return ST_OK;
}

StatusCode srch_select(const Registry *reg, const Fields *fields, Deal *out, int *count,
                       int max_out) {
    Criteria criteria;
    int index = 0;
    int picked = 0;
    StatusCode status = srch_parse(fields, &criteria);
    if (status != ST_OK) {
        return status;
    }
    for (index = 0; index < reg->count; index += 1) {
        const Deal *deal = &reg->deals[index];
        if (criteria.has_region && strcmp(deal->region, criteria.region) != 0) {
            continue;
        }
        if (criteria.has_status && deal->status != (criteria.status[0] == 'O' ? DEAL_OPEN :
            (criteria.status[0] == 'C' ? DEAL_CLOSED : DEAL_REFUNDED))) {
            continue;
        }
        if (deal->amount < criteria.low || deal->amount > criteria.high) {
            continue;
        }
        if (picked >= max_out) {
            return ST_LIMIT;
        }
        dom_clone(deal, &out[picked]);
        picked += 1;
    }
    sort_deals(&criteria, out, picked);
    if (picked > criteria.limit) {
        picked = criteria.limit;
    }
    *count = picked;
    return ST_OK;
}

static int row_before(const Row *left, const Row *right) {
    if (left->revenue != right->revenue) {
        return left->revenue > right->revenue;
    }
    if (left->deals != right->deals) {
        return left->deals > right->deals;
    }
    return strcmp(left->rep, right->rep) < 0;
}

StatusCode srch_leaderboard(const Registry *reg, const Fields *fields, Row *out, int *count,
                            int max_rows) {
    static const char *const kAllowed[1] = {"k"};
    int index = 0;
    int rows = 0;
    int64_t k = 0;
    StatusCode status = ST_OK;
    const char *value = NULL;
    if (!key_allowed(fields, kAllowed, 1)) {
        return ST_BAD_ARG;
    }
    value = lex_value(fields, "k");
    if (value == NULL) {
        return ST_BAD_ARG;
    }
    status = lex_int(value, 1, 20, &k);
    if (status != ST_OK) {
        return status;
    }
    for (index = 0; index < reg->count; index += 1) {
        const Deal *deal = &reg->deals[index];
        int found = 0;
        int pos = 0;
        if (deal->status != DEAL_CLOSED) {
            continue;
        }
        for (pos = 0; pos < rows; pos += 1) {
            if (strcmp(out[pos].rep, deal->rep) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            if (rows >= max_rows) {
                return ST_LIMIT;
            }
            strcpy(out[rows].rep, deal->rep);
            out[rows].revenue = 0;
            out[rows].deals = 0;
            pos = rows;
            rows += 1;
        }
        out[pos].revenue += deal->amount;
        out[pos].deals += 1;
    }
    for (index = 1; index < rows; index += 1) {
        Row key = out[index];
        int pos = index - 1;
        while (pos >= 0 && row_before(&key, &out[pos])) {
            out[pos + 1] = out[pos];
            pos -= 1;
        }
        out[pos + 1] = key;
    }
    if (rows > (int)k) {
        rows = (int)k;
    }
    *count = rows;
    return ST_OK;
}
