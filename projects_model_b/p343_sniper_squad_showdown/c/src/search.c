#include "common.h"

bool srch_matches(const Operative *row, const char *status, int64_t min_skill) {
    if (strcmp(status, "ALL") != 0 && strcmp(dom_op_name(row->status),
                                              status) != 0) {
        return false;
    }
    return row->skill >= min_skill;
}

int srch_compare(const Operative *left, const Operative *right,
                 const char *sort_key) {
    if (strcmp(sort_key, "skill") == 0) {
        if (left->skill != right->skill) {
            return left->skill > right->skill ? -1 : 1;
        }
    } else if (strcmp(sort_key, "score") == 0) {
        if (left->score != right->score) {
            return left->score > right->score ? -1 : 1;
        }
    }
    if (strcmp(left->oid, right->oid) == 0) {
        return 0;
    }
    return strcmp(left->oid, right->oid) < 0 ? -1 : 1;
}

int srch_select(Registry *reg, const char *status, int64_t min_skill,
                const char *sort_key, bool has_limit, int64_t limit,
                Operative *out[], int cap) {
    int count = 0;
    int index = 0;
    int cursor = 0;

    for (; index < reg->count; ++index) {
        if (count >= cap) {
            break;
        }
        if (srch_matches(&reg->rows[index], status, min_skill)) {
            out[count] = &reg->rows[index];
            count += 1;
        }
    }
    index = 1;
    while (index < count) {
        Operative *probe = out[index];
        cursor = index - 1;
        while (cursor >= 0) {
            if (srch_compare(out[cursor], probe, sort_key) <= 0) {
                break;
            }
            out[cursor + 1] = out[cursor];
            cursor -= 1;
        }
        out[cursor + 1] = probe;
        index += 1;
    }
    if (has_limit && limit >= 0 && limit < (int64_t)count) {
        count = (int)limit;
    }
    return count;
}

bool srch_status_valid(const char *status) {
    if (strcmp(status, "ALL") == 0) {
        return true;
    }
    if (strcmp(status, "READY") == 0 || strcmp(status, "DEPLOYED") == 0 ||
        strcmp(status, "KIA") == 0) {
        return true;
    }
    return false;
}

int64_t srch_lower_median(const int64_t *values, int count) {
    int64_t copy[MAX_PICK];
    int index = 0;
    int cursor = 0;

    if (count <= 0) {
        return 0;
    }
    if (count > MAX_PICK) {
        count = MAX_PICK;
    }
    for (; index < count; ++index) {
        copy[index] = values[index];
    }
    index = 1;
    while (index < count) {
        const int64_t probe = copy[index];
        cursor = index - 1;
        while (cursor >= 0 && copy[cursor] > probe) {
            copy[cursor + 1] = copy[cursor];
            cursor -= 1;
        }
        copy[cursor + 1] = probe;
        index += 1;
    }
    return copy[(count - 1) / 2];
}

int64_t srch_spread(const int64_t *values, int count) {
    int64_t low = 0;
    int64_t high = 0;
    int index = 0;

    if (count <= 0) {
        return 0;
    }
    low = values[0];
    high = values[0];
    for (; index < count; ++index) {
        if (values[index] < low) {
            low = values[index];
        }
        if (values[index] > high) {
            high = values[index];
        }
    }
    return high - low;
}
