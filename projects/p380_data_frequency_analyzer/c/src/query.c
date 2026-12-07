#include "app.h"

int lower_bound(const long long *arr, int n, long long target) {
    int low = 0;
    int high = n;
    while (low < high) {
        int mid = (low + high) / 2;
        if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

int upper_bound(const long long *arr, int n, long long target) {
    int low = 0;
    int high = n;
    while (low < high) {
        int mid = (low + high) / 2;
        if (arr[mid] <= target) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

void freq_table(const Dataset *ds, bool has_low, long long low, bool has_high, long long high,
                FreqRow **out_rows, int *out_n, long long *matched) {
    int capacity = ds->len > 0 ? ds->len : 1;
    *out_rows = NULL;
    *out_n = 0;
    *matched = 0;
    long long *ordered = (long long *)malloc(sizeof(long long) * (size_t)capacity);
    FreqRow *rows = (FreqRow *)malloc(sizeof(FreqRow) * (size_t)capacity);
    if (ordered == NULL || rows == NULL) {
        free(ordered);
        free(rows);
        return;
    }
    if (ds->len > 0) {
        memcpy(ordered, ds->values, sizeof(long long) * (size_t)ds->len);
    }
    int i = 1;
    while (i < ds->len) {
        long long key = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > key) {
            ordered[j + 1] = ordered[j];
            j -= 1;
        }
        ordered[j + 1] = key;
        i += 1;
    }
    int begin = has_low ? lower_bound(ordered, ds->len, low) : 0;
    int end = has_high ? upper_bound(ordered, ds->len, high) : ds->len;
    int count = 0;
    i = begin;
    while (i < end) {
        long long value = ordered[i];
        int amount = 0;
        while (i < end && ordered[i] == value) {
            amount += 1;
            i += 1;
        }
        rows[count].value = value;
        rows[count].count = amount;
        count += 1;
    }
    *matched = (long long)(end - begin);
    *out_rows = rows;
    *out_n = count;
    free(ordered);
}

int find_first(const Dataset *ds, long long value) {
    int i = 0;
    while (i < ds->len) {
        if (ds->values[i] == value) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int count_distinct(const Dataset *ds) {
    if (ds->len == 0) {
        return 0;
    }
    int total = 0;
    int i = 0;
    while (i < ds->len) {
        bool seen = false;
        int j = 0;
        while (j < i) {
            if (ds->values[j] == ds->values[i]) {
                seen = true;
                break;
            }
            j += 1;
        }
        if (!seen) {
            total += 1;
        }
        i += 1;
    }
    return total;
}
