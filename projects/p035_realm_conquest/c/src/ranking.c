#include "app.h"

int score_of(const Realm *realm) {
    return realm->troops * 3 + realm->gold * 2 + realm->defense * 5;
}

static int compare_rank(const void *left, const void *right) {
    const Realm *a = *(const Realm *const *)left;
    const Realm *b = *(const Realm *const *)right;
    int left_score = score_of(a);
    int right_score = score_of(b);
    if (left_score != right_score) {
        if (left_score > right_score) {
            return -1;
        }
        return 1;
    }
    if (a->rid < b->rid) {
        return -1;
    }
    if (a->rid > b->rid) {
        return 1;
    }
    return 0;
}

void cmd_rank(Store *store, char **args, int argc) {
    if (!store->active) {
        print_err("UNINIT");
        return;
    }
    if (argc != 1) {
        print_err("ARG");
        return;
    }
    int limit = 0;
    if (!parse_int(args[0], &limit) || limit < 1 || limit > 1000) {
        print_err("ARG");
        return;
    }
    Realm *rows[MAX_REALMS];
    int count = find_owned(store, rows);
    qsort(rows, (size_t)count, sizeof(Realm *), compare_rank);
    if (count > limit) {
        count = limit;
    }
    printf("RANK %d\n", count);
    for (int i = 0; i < count; i += 1) {
        printf("%d %d\n", rows[i]->rid, score_of(rows[i]));
    }
}

Realm *leader(Store *store) {
    if (store->count == 0) {
        return NULL;
    }
    Realm *best = &store->realms[0];
    int best_score = score_of(best);
    for (int i = 1; i < store->count; i += 1) {
        Realm *realm = &store->realms[i];
        int current = score_of(realm);
        if (current > best_score || (current == best_score && realm->rid < best->rid)) {
            best = realm;
            best_score = current;
        }
    }
    return best;
}
