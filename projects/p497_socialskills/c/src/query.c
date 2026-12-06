#include "app.h"

static int compare_uid(const void *left, const void *right) {
    const User *a = (const User *)left;
    const User *b = (const User *)right;
    return strcmp(a->uid, b->uid);
}

int sorted_users(const Store *store, User *out, int max_out) {
    int total = 0;
    for (int pos = 0; pos < store->count && total < max_out; pos += 1) {
        user_copy(&out[total], &store->items[pos]);
        total += 1;
    }
    qsort(out, (size_t)total, sizeof(User), compare_uid);
    return total;
}

int filter_min(const Store *store, int skill, int minimum, User *out, int max_out) {
    User view[MAX_USERS];
    int total = sorted_users(store, view, MAX_USERS);
    int used = 0;
    for (int pos = 0; pos < total; pos += 1) {
        if (view[pos].scores[skill] >= minimum && used < max_out) {
            user_copy(&out[used], &view[pos]);
            used += 1;
        }
    }
    return used;
}

int count_at_least(const Store *store, int skill, int minimum) {
    int total = 0;
    for (int pos = 0; pos < store->count; pos += 1) {
        if (store->items[pos].scores[skill] >= minimum) {
            total += 1;
        }
    }
    return total;
}

int active_count(const Store *store, int skill) {
    int total = 0;
    for (int pos = 0; pos < store->count; pos += 1) {
        if (is_active(&store->items[pos], skill)) {
            total += 1;
        }
    }
    return total;
}

int lookup_prefix(const Store *store, const char *prefix, User *out, int max_out) {
    User view[MAX_USERS];
    int total = sorted_users(store, view, MAX_USERS);
    int used = 0;
    size_t need = strlen(prefix);
    for (int pos = 0; pos < total && used < max_out; pos += 1) {
        if (need <= strlen(view[pos].uid) && strncmp(view[pos].uid, prefix, need) == 0) {
            user_copy(&out[used], &view[pos]);
            used += 1;
        }
    }
    return used;
}
