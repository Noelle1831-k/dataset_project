#include "app.h"

int volume_sort_key(const Volume *vol) {
    int id = -1;
    if (!numeric_id(vol->vid, 'V', &id)) {
        return -1;
    }
    return id;
}

static int compare_volume_ptr(const void *left, const void *right) {
    const Volume *a = *(const Volume *const *)left;
    const Volume *b = *(const Volume *const *)right;
    int ka = volume_sort_key(a);
    int kb = volume_sort_key(b);
    if (ka < kb) {
        return -1;
    }
    if (ka > kb) {
        return 1;
    }
    return 0;
}

int sorted_volumes(Vault *vault, Volume **out, int max) {
    int n = 0;
    for (int i = 0; i < vault->count && n < max; i += 1) {
        out[n] = &vault->vols[i];
        n += 1;
    }
    if (n > 1) {
        qsort(out, (size_t)n, sizeof(Volume *), compare_volume_ptr);
    }
    return n;
}

Volume *rank_best(Volume **vols, int n) {
    Volume *best = NULL;
    long long best_value = 0;
    for (int i = 0; i < n; i += 1) {
        long long value = volume_savings(vols[i]);
        if (best == NULL) {
            best = vols[i];
            best_value = value;
            continue;
        }
        if (value > best_value) {
            best = vols[i];
            best_value = value;
        } else if (value == best_value &&
                   volume_sort_key(vols[i]) < volume_sort_key(best)) {
            best = vols[i];
        }
    }
    return best;
}

int select_recent(const Volume *vol, int limit, Snapshot *out, int max) {
    int cap = limit;
    if (cap > MAX_LIMIT) {
        cap = MAX_LIMIT;
    }
    if (cap < MIN_LIMIT) {
        return 0;
    }
    int chosen = 0;
    int index = vol->snap_count - 1;
    while (index >= 0 && chosen < cap && chosen < max) {
        out[chosen] = vol->snaps[index];
        chosen += 1;
        index -= 1;
    }
    return chosen;
}
