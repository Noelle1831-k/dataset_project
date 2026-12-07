#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->dur != b->dur) {
        if (a->dur < b->dur) {
            return 1;
        }
        return -1;
    }
    return strcmp(a->id, b->id);
}

int ranking_rank(const Record *records, int n, int k, Record *out) {
    int kept = n;
    for (int i = 0; i < n; i += 1) {
        out[i] = records[i];
    }
    qsort(out, (size_t)kept, sizeof(Record), compare_rank);
    if (k > 0 && kept > k) {
        kept = k;
    }
    return kept;
}

void ranking_format(const Record *ordered, int n, char *out, int cap) {
    int used = snprintf(out, (size_t)cap, "OK %d", n);
    for (int i = 0; i < n; i += 1) {
        if (used >= cap) {
            break;
        }
        used += snprintf(out + used, (size_t)(cap - used), "\n%d %s %s %d",
                         i + 1, ordered[i].id, ordered[i].mode, ordered[i].dur);
    }
}
