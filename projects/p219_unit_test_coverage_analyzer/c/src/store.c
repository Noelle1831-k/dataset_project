#include "app.h"

static const TestCase *g_order[MAX_TESTS];

static void copy_id(char *dst, const char *src) {
    snprintf(dst, MAX_ID_LEN + 1, "%s", src);
}

static int cmp_by_range(const void *pa, const void *pb) {
    const TestCase *a = *(const TestCase * const *)pa;
    const TestCase *b = *(const TestCase * const *)pb;
    if (a->lo != b->lo) {
        return (a->lo < b->lo) ? -1 : 1;
    }
    if (a->hi != b->hi) {
        return (a->hi < b->hi) ? -1 : 1;
    }
    return 0;
}

static int order_tests(const Store *store, const char *fid) {
    int n = 0;
    for (int i = 0; i < store->test_count; i++) {
        if (strcmp(store->tests[i].fid, fid) == 0) {
            g_order[n] = &store->tests[i];
            n++;
        }
    }
    qsort(g_order, (size_t)n, sizeof(g_order[0]), cmp_by_range);
    return n;
}

void store_init(Store *store) {
    store->file_count = 0;
    store->test_count = 0;
    store->grand_total = 0;
}

SourceFile *store_file(Store *store, const char *fid) {
    for (int i = 0; i < store->file_count; i++) {
        if (strcmp(store->files[i].fid, fid) == 0) {
            return &store->files[i];
        }
    }
    return NULL;
}

void store_add_file(Store *store, const char *fid, int total) {
    SourceFile *src = &store->files[store->file_count];
    copy_id(src->fid, fid);
    src->total = total;
    store->file_count++;
    store->grand_total += total;
}

bool store_remove_file(Store *store, const char *fid) {
    for (int i = 0; i < store->file_count; i++) {
        if (strcmp(store->files[i].fid, fid) == 0) {
            store->grand_total -= store->files[i].total;
            for (int j = i + 1; j < store->file_count; j++) {
                store->files[j - 1] = store->files[j];
            }
            store->file_count--;
            return true;
        }
    }
    return false;
}

TestCase *store_test(Store *store, const char *tid) {
    for (int i = 0; i < store->test_count; i++) {
        if (strcmp(store->tests[i].tid, tid) == 0) {
            return &store->tests[i];
        }
    }
    return NULL;
}

int store_add_test(Store *store, const char *tid, const char *fid, int lo, int hi) {
    TestCase *test = &store->tests[store->test_count];
    copy_id(test->tid, tid);
    copy_id(test->fid, fid);
    test->lo = lo;
    test->hi = hi;
    store->test_count++;
    return store_covered(store, fid);
}

bool store_remove_test(Store *store, const char *tid, TestCase *out) {
    for (int i = 0; i < store->test_count; i++) {
        if (strcmp(store->tests[i].tid, tid) == 0) {
            *out = store->tests[i];
            for (int j = i + 1; j < store->test_count; j++) {
                store->tests[j - 1] = store->tests[j];
            }
            store->test_count--;
            return true;
        }
    }
    return false;
}

bool store_has_tests(const Store *store, const char *fid) {
    for (int i = 0; i < store->test_count; i++) {
        if (strcmp(store->tests[i].fid, fid) == 0) {
            return true;
        }
    }
    return false;
}

int store_covered(const Store *store, const char *fid) {
    int n = order_tests(store, fid);
    int covered = 0;
    int cur_lo = 0;
    int cur_hi = 0;
    bool open = false;
    for (int i = 0; i < n; i++) {
        int lo = g_order[i]->lo;
        int hi = g_order[i]->hi;
        if (!open) {
            cur_lo = lo;
            cur_hi = hi;
            open = true;
        } else if (lo <= cur_hi + 1) {
            if (hi > cur_hi) {
                cur_hi = hi;
            }
        } else {
            covered += cur_hi - cur_lo + 1;
            cur_lo = lo;
            cur_hi = hi;
        }
    }
    if (open) {
        covered += cur_hi - cur_lo + 1;
    }
    return covered;
}

int store_merged(const Store *store, const char *fid, int *los, int *his, int cap) {
    int n = order_tests(store, fid);
    int count = 0;
    int i = 0;
    while (i < n) {
        int lo = g_order[i]->lo;
        int hi = g_order[i]->hi;
        i++;
        while (i < n && g_order[i]->lo <= hi + 1) {
            if (g_order[i]->hi > hi) {
                hi = g_order[i]->hi;
            }
            i++;
        }
        if (count < cap) {
            los[count] = lo;
            his[count] = hi;
        }
        count++;
    }
    return count;
}
