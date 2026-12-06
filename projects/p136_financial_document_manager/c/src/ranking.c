#include "app.h"

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const Document *left = *(const Document *const *)left_ptr;
    const Document *right = *(const Document *const *)right_ptr;
    if (left->amount != right->amount) {
        return left->amount > right->amount ? -1 : 1;
    }
    if (left->due != right->due) {
        return left->due < right->due ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

const char *top_documents(Store *store, char **args, int nargs, RowList *rows) {
    int k = 0;
    bool is_all = false;
    DocType dtype = TYPE_INVOICE;
    rows->items = NULL;
    rows->count = 0;
    if (nargs != 2) {
        return "ERR SYNTAX";
    }
    if (!valid_k(args[0], &k)) {
        return "ERR ARG";
    }
    if (!parse_type_or_all(args[1], &is_all, &dtype)) {
        return "ERR ARG";
    }
    if (store->count > 0) {
        rows->items = (Document **)malloc((size_t)store->count * sizeof(Document *));
        if (rows->items == NULL) {
            return "ERR ARG";
        }
    }
    for (int index = 0; index < store->count; index += 1) {
        Document *doc = &store->items[index];
        if (is_all || doc->dtype == dtype) {
            rows->items[rows->count] = doc;
            rows->count += 1;
        }
    }
    if (rows->count > 1) {
        qsort(rows->items, (size_t)rows->count, sizeof(Document *), compare_rank);
    }
    if (rows->count > k) {
        rows->count = k;
    }
    return NULL;
}
