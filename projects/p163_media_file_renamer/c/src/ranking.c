#include "app.h"

int cmp_ll(long long left, long long right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

bool rank_before(Media *left, Media *right, const char *key) {
    int diff = 0;
    if (strcmp(key, "name") == 0) {
        diff = strcmp(left->name, right->name);
    } else if (strcmp(key, "date") == 0) {
        diff = cmp_ll(left->date, right->date);
    } else if (strcmp(key, "size") == 0) {
        diff = -cmp_ll(left->size, right->size);
    } else {
        diff = -cmp_ll(left->dur, right->dur);
    }
    if (diff != 0) {
        return diff < 0;
    }
    return strcmp(left->id, right->id) < 0;
}

int rank_pool(Store *st, const char *key, Media **out) {
    int n = sorted_items(st, out);
    for (int i = 1; i < n; i++) {
        Media *current = out[i];
        int j = i - 1;
        while (j >= 0 && rank_before(current, out[j], key)) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = current;
    }
    return n;
}

bool rank_list(Store *st, char **args, int n, Reject *err) {
    if (!require_arity(n, 2, err)) {
        return false;
    }
    long long want = 0;
    if (!parse_int(args[0], &want)) {
        raise_error(err, "ARG");
        return false;
    }
    if (want < 1 || want > 100) {
        raise_error(err, "RANGE");
        return false;
    }
    const char *key = args[1];
    if (strcmp(key, "size") != 0 && strcmp(key, "dur") != 0 && strcmp(key, "date") != 0 &&
        strcmp(key, "name") != 0) {
        raise_error(err, "KEY");
        return false;
    }
    Media *pool[MAX_ITEMS];
    int total = rank_pool(st, key, pool);
    int take = (int)want;
    if (take > total) {
        take = total;
    }
    printf("OK RANK %d\n", take);
    for (int pos = 0; pos < take; pos++) {
        Media *rec = pool[pos];
        if (strcmp(key, "name") == 0) {
            printf("R %d %s %s %s\n", pos + 1, rec->id, rec->name, rec->name);
        } else if (strcmp(key, "size") == 0) {
            printf("R %d %s %s %lld\n", pos + 1, rec->id, rec->name, rec->size);
        } else if (strcmp(key, "dur") == 0) {
            printf("R %d %s %s %lld\n", pos + 1, rec->id, rec->name, rec->dur);
        } else {
            printf("R %d %s %s %lld\n", pos + 1, rec->id, rec->name, rec->date);
        }
    }
    return true;
}
