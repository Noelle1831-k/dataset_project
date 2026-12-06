#include "app.h"

static int compare_amount(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

const char *stats_documents(Store *store, char **args, int nargs, char *out, size_t cap) {
    bool is_all = false;
    DocType dtype = TYPE_INVOICE;
    int count = 0;
    int active = 0;
    int expired = 0;
    int median = 0;
    long long total = 0;
    int *amounts = NULL;
    if (nargs != 1) {
        return "ERR SYNTAX";
    }
    if (!parse_type_or_all(args[0], &is_all, &dtype)) {
        return "ERR ARG";
    }
    if (store->count > 0) {
        amounts = (int *)malloc((size_t)store->count * sizeof(int));
        if (amounts == NULL) {
            return "ERR ARG";
        }
    }
    for (int index = 0; index < store->count; index += 1) {
        Document *doc = &store->items[index];
        if (!is_all && doc->dtype != dtype) {
            continue;
        }
        amounts[count] = doc->amount;
        count += 1;
        total += doc->amount;
        if (strcmp(document_status(doc), "ACTIVE") == 0) {
            active += 1;
        } else {
            expired += 1;
        }
    }
    if (count == 0) {
        free(amounts);
        snprintf(out, cap, "STATS 0 0 0 0 0 0 0 0");
        return NULL;
    }
    qsort(amounts, (size_t)count, sizeof(int), compare_amount);
    int middle = count / 2;
    if (count % 2 == 1) {
        median = amounts[middle];
    } else {
        median = (amounts[middle - 1] + amounts[middle]) / 2;
    }
    snprintf(out, cap, "STATS %d %lld %lld %d %d %d %d %d", count, total, total / count,
             median, active, expired, amounts[count - 1], amounts[0]);
    free(amounts);
    return NULL;
}
