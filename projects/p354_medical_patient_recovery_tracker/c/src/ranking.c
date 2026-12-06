#include "app.h"

int rank_less(const Patient *a, const Patient *b, const char *field, int direction) {
    long long va = field_value(a, field);
    long long vb = field_value(b, field);
    if (va != vb) {
        if (direction < 0) {
            return va > vb;
        }
        return va < vb;
    }
    return strcmp(a->id, b->id) < 0;
}

int top_k(Store *store, long long k, const char *field, Patient *out, int cap) {
    int n = store->count;
    if (n <= 0) {
        return 0;
    }
    int m = n;
    if (m > cap) {
        m = cap;
    }
    int i = 0;
    while (i < m) {
        out[i] = store->items[i];
        i += 1;
    }
    int a = 1;
    while (a < m) {
        Patient key = out[a];
        int b = a - 1;
        while (b >= 0 && !rank_less(&out[b], &key, field, -1)) {
            out[b + 1] = out[b];
            b -= 1;
        }
        out[b + 1] = key;
        a += 1;
    }
    long long limit = k;
    if (limit > (long long)m) {
        limit = (long long)m;
    }
    if (limit < 0) {
        limit = 0;
    }
    return (int)limit;
}

void run_rank(Store *store, char *args[], int argc) {
    if (argc != 2) {
        printf("ERR ARGS\n");
        return;
    }
    long long k = 0;
    if (!to_int(args[0], &k)) {
        printf("ERR ARGS\n");
        return;
    }
    if (k < 0) {
        printf("ERR RANGE\n");
        return;
    }
    if (!valid_num_field(args[1])) {
        printf("ERR FIELD\n");
        return;
    }
    if (store->count == 0) {
        printf("NONE\n");
        return;
    }
    int cap = store->count;
    Patient *pool = (Patient *)malloc((size_t)cap * sizeof(Patient));
    if (pool == NULL) {
        printf("NONE\n");
        return;
    }
    int picked = top_k(store, k, args[1], pool, cap);
    if (picked == 0) {
        printf("NONE\n");
        free(pool);
        return;
    }
    int i = 0;
    while (i < picked) {
        printf("%s %lld\n", pool[i].id, field_value(&pool[i], args[1]));
        i += 1;
    }
    free(pool);
}

int bottom_k(Store *store, long long k, const char *field, Patient *out, int cap) {
    int m = store->count;
    if (m > cap) {
        m = cap;
    }
    int i = 0;
    while (i < m) {
        out[i] = store->items[i];
        i += 1;
    }
    int a = 1;
    while (a < m) {
        Patient key = out[a];
        int b = a - 1;
        while (b >= 0 && !rank_less(&out[b], &key, field, 1)) {
            out[b + 1] = out[b];
            b -= 1;
        }
        out[b + 1] = key;
        a += 1;
    }
    long long limit = k;
    if (limit > (long long)m) {
        limit = (long long)m;
    }
    if (limit < 0) {
        limit = 0;
    }
    return (int)limit;
}
