#include "app.h"

static int compare_run_id(const void *a, const void *b) {
    const RunRecord *ra = (const RunRecord *)a;
    const RunRecord *rb = (const RunRecord *)b;
    if (ra->run_id < rb->run_id) {
        return -1;
    }
    if (ra->run_id > rb->run_id) {
        return 1;
    }
    return 0;
}

int select_all(Store *st, RunRecord *out, int cap) {
    int n = st->run_count;
    if (n > cap) {
        n = cap;
    }
    int i = 0;
    while (i < n) {
        out[i] = st->runs[i];
        i += 1;
    }
    qsort(out, (size_t)n, sizeof(RunRecord), compare_run_id);
    return n;
}

int select_by_verdict(Store *st, const char *verdict, RunRecord *out, int cap) {
    int n = 0;
    int i = 0;
    while (i < st->run_count && n < cap) {
        if (strcmp(st->runs[i].verdict, verdict) == 0) {
            out[n] = st->runs[i];
            n += 1;
        }
        i += 1;
    }
    qsort(out, (size_t)n, sizeof(RunRecord), compare_run_id);
    return n;
}

bool filter_query(Store *st, const char *raw, bool has_filter, RunRecord *out,
                  int cap, int *count, char *err) {
    if (!has_filter) {
        *count = select_all(st, out, cap);
        return true;
    }
    char canonical[MAX_ID_LEN];
    if (!parse_verdict(raw, canonical)) {
        strcpy(err, "BADARG");
        return false;
    }
    *count = select_by_verdict(st, canonical, out, cap);
    return true;
}

void count_by_verdict(Store *st, int *exergic, int *endergic, int *neutral) {
    *exergic = 0;
    *endergic = 0;
    *neutral = 0;
    int i = 0;
    while (i < st->run_count) {
        const char *v = st->runs[i].verdict;
        if (strcmp(v, "EXERGIC") == 0) {
            *exergic += 1;
        } else if (strcmp(v, "ENDERGIC") == 0) {
            *endergic += 1;
        } else {
            *neutral += 1;
        }
        i += 1;
    }
}
