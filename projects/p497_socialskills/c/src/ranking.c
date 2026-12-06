#include "app.h"

int comes_before(const User *left, const User *right, int skill) {
    if (left->scores[skill] != right->scores[skill]) {
        return left->scores[skill] > right->scores[skill];
    }
    if (left->xp != right->xp) {
        return left->xp > right->xp;
    }
    return strcmp(left->uid, right->uid) < 0;
}

int order_users(const Store *store, int skill, User *out, int max_out) {
    int total = sorted_users(store, out, max_out);
    int pos = 1;
    while (pos < total) {
        User item;
        user_copy(&item, &out[pos]);
        int scan = pos - 1;
        while (scan >= 0 && comes_before(&item, &out[scan], skill)) {
            user_copy(&out[scan + 1], &out[scan]);
            scan -= 1;
        }
        user_copy(&out[scan + 1], &item);
        pos += 1;
    }
    return total;
}

int top_users(const Store *store, int skill, int limit, User *out, int max_out) {
    User view[MAX_USERS];
    int total = order_users(store, skill, view, MAX_USERS);
    int used = 0;
    for (int pos = 0; pos < total; pos += 1) {
        if (used >= limit || used >= max_out) {
            break;
        }
        user_copy(&out[used], &view[pos]);
        used += 1;
    }
    return used;
}

void format_rank(int rank, const User *user, int skill, char *out, int out_size) {
    snprintf(out, (size_t)out_size, "RANK %d %s %s %d %lld", rank, user->uid, user->name, user->scores[skill], user->xp);
}
