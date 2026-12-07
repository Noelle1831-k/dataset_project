#include "app.h"

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a != b) {
        return (a < b) ? -1 : 1;
    }
    return 0;
}

int bps_of(int covered, int total) {
    if (total <= 0) {
        return 0;
    }
    long long scaled = (long long)covered * 10000LL;
    return (int)(scaled / (long long)total);
}

int median_int(int *values, int n) {
    if (n <= 0) {
        return 0;
    }
    qsort(values, (size_t)n, sizeof(int), cmp_int);
    int mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

void summary_line(const Store *store) {
    int per_file[MAX_FILES];
    int files = store->file_count;
    int covered = 0;
    int sum = 0;
    int full = 0;
    int empty = 0;
    for (int i = 0; i < files; i++) {
        const char *fid = store->files[i].fid;
        int own = store_covered(store, fid);
        int bps = bps_of(own, store->files[i].total);
        covered += own;
        per_file[i] = bps;
        sum += bps;
        if (bps == 10000) {
            full++;
        } else if (bps == 0) {
            empty++;
        }
    }
    int total = (int)store->grand_total;
    int overall = bps_of(covered, total);
    int mean = (files > 0) ? (sum / files) : 0;
    int median = median_int(per_file, files);
    printf("STATS files=%d covered=%d/%d bps=%d mean=%d median=%d full=%d empty=%d\n",
           files, covered, total, overall, mean, median, full, empty);
}
