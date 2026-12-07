#include "common.h"

static SortMode active_mode = SORT_AMOUNT_DESC;

static int compare_docs(const void *left_raw, const void *right_raw) {
    const Document *left = left_raw;
    const Document *right = right_raw;
    if (active_mode == SORT_AMOUNT_DESC && left->amount != right->amount) {
        return left->amount > right->amount ? -1 : 1;
    }
    if (active_mode == SORT_AMOUNT_ASC && left->amount != right->amount) {
        return left->amount < right->amount ? -1 : 1;
    }
    if (active_mode == SORT_SECURITY_DESC && left->security != right->security) {
        return left->security > right->security ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static int compare_categories(const void *left_raw, const void *right_raw) {
    const CategoryTotal *left = left_raw;
    const CategoryTotal *right = right_raw;
    if (left->amount != right->amount) {
        return left->amount > right->amount ? -1 : 1;
    }
    return strcmp(left->name, right->name);
}

bool srch_mode(const char *token, SortMode *mode) {
    if (strcmp(token, "amount_desc") == 0) {
        *mode = SORT_AMOUNT_DESC;
    } else if (strcmp(token, "amount_asc") == 0) {
        *mode = SORT_AMOUNT_ASC;
    } else if (strcmp(token, "security_desc") == 0) {
        *mode = SORT_SECURITY_DESC;
    } else if (strcmp(token, "id_asc") == 0) {
        *mode = SORT_ID_ASC;
    } else {
        return false;
    }
    return true;
}

void srch_filter(const Registry *reg, const char *category, int64_t minimum,
                 int64_t maximum, int64_t security, SortMode mode, int64_t limit,
                 Document *rows, int *count) {
    Document source[MAX_DOCS];
    int source_count = 0;
    reg_records(reg, source, &source_count);
    int selected = 0;
    for (int index = 0; index < source_count; index++) {
        const Document *doc = &source[index];
        if (strcmp(category, "*") != 0 && strcmp(doc->category, category) != 0) {
            continue;
        }
        if (doc->amount < minimum || doc->amount > maximum ||
            doc->security < security) {
            continue;
        }
        rows[selected++] = *doc;
    }
    active_mode = mode;
    qsort(rows, (size_t)selected, sizeof(Document), compare_docs);
    if (limit > 0 && selected > (int)limit) {
        selected = (int)limit;
    }
    *count = selected;
}

int srch_top(const Document *docs, int count, int64_t day, int top_k,
             CategoryTotal *out, int max_categories) {
    CategoryTotal groups[MAX_CATEGORIES];
    int group_count = 0;
    for (int index = 0; index < count; index++) {
        const Document *doc = &docs[index];
        if (dom_state(doc, day) == DOC_EXPIRED) {
            continue;
        }
        int found = -1;
        for (int slot = 0; slot < group_count; slot++) {
            if (strcmp(groups[slot].name, doc->category) == 0) {
                found = slot;
                break;
            }
        }
        if (found < 0) {
            if (group_count >= MAX_CATEGORIES) {
                continue;
            }
            found = group_count++;
            memset(&groups[found], 0, sizeof(CategoryTotal));
            snprintf(groups[found].name, sizeof(groups[found].name), "%s", doc->category);
        }
        groups[found].count += 1;
        groups[found].amount += doc->amount;
    }
    qsort(groups, (size_t)group_count, sizeof(CategoryTotal), compare_categories);
    int emitted = group_count;
    if (emitted > top_k) {
        emitted = top_k;
    }
    if (emitted > max_categories) {
        emitted = max_categories;
    }
    for (int index = 0; index < emitted; index++) {
        out[index] = groups[index];
    }
    return emitted;
}
