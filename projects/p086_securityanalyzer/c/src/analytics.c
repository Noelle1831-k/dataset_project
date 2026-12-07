#include "app.h"

long long lower_median(const long long values[], int n) {
    if (n == 0) {
        return 0;
    }
    long long sorted[MAX_ASSETS];
    for (int i = 0; i < n; i += 1) {
        sorted[i] = values[i];
    }
    for (int i = 1; i < n; i += 1) {
        long long key = sorted[i];
        int j = i - 1;
        while (j >= 0 && sorted[j] > key) {
            sorted[j + 1] = sorted[j];
            j -= 1;
        }
        sorted[j + 1] = key;
    }
    return sorted[(n - 1) / 2];
}

int critical_count(Store *store) {
    int count = 0;
    for (int i = 0; i < store->vuln_count; i += 1) {
        Vuln *vuln = &store->vulns[i];
        if (vuln->patched == 0 && vuln->severity == 4) {
            count += 1;
        }
    }
    return count;
}

void audit_summary(Store *store) {
    long long scores[MAX_ASSETS];
    long long total = 0;
    int assets = store->asset_count;
    asset_scores(store, scores);
    for (int i = 0; i < assets; i += 1) {
        total += scores[i];
    }
    long long mean = 0;
    if (assets > 0) {
        mean = total / assets;
    }
    long long median = lower_median(scores, assets);
    int vulns = store->vuln_count;
    int opened = 0;
    for (int i = 0; i < vulns; i += 1) {
        if (store->vulns[i].patched == 0) {
            opened += 1;
        }
    }
    int patched = vulns - opened;
    printf("AUDIT assets=%d vulns=%d unpatched=%d patched=%d", assets, vulns, opened, patched);
    printf(" total_risk=%lld mean_risk=%lld median_risk=%lld critical=%d\n", total, mean,
           median, critical_count(store));
}
