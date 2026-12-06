#include "app.h"

static int compare_id(const void *left_ptr, const void *right_ptr) {
    const Document *left = *(const Document *const *)left_ptr;
    const Document *right = *(const Document *const *)right_ptr;
    return strcmp(left->id, right->id);
}

const char *list_documents(Store *store, char **args, int nargs, RowList *rows) {
    bool is_all = false;
    DocType dtype = TYPE_INVOICE;
    rows->items = NULL;
    rows->count = 0;
    if (nargs != 2) {
        return "ERR SYNTAX";
    }
    if (!parse_type_or_all(args[0], &is_all, &dtype)) {
        return "ERR ARG";
    }
    if (strcmp(args[1], "ALL") != 0 && strcmp(args[1], "ACTIVE") != 0 &&
        strcmp(args[1], "EXPIRED") != 0) {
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
        if (!is_all && doc->dtype != dtype) {
            continue;
        }
        if (strcmp(args[1], "ALL") != 0 && strcmp(document_status(doc), args[1]) != 0) {
            continue;
        }
        rows->items[rows->count] = doc;
        rows->count += 1;
    }
    if (rows->count > 1) {
        qsort(rows->items, (size_t)rows->count, sizeof(Document *), compare_id);
    }
    return NULL;
}
