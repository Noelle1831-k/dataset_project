#include "app.h"

long long progress_bps(long long balance, long long target) {
    if (target <= 0) {
        if (balance > 0) {
            return PROGRESS_CAP;
        }
        return 0;
    }
    if (balance >= target) {
        return PROGRESS_CAP;
    }
    if (balance <= 0) {
        return 0;
    }
    return (balance * 10000) / target;
}

void cmd_report(Store *store) {
    long long total_balance = 0;
    long long total_target = 0;
    long long sum_bps = 0;
    long long met = 0;
    int accounts = store_count(store);
    int i = 0;
    store_totals(store, &total_balance, &total_target);
    while (i < MAX_ACCOUNTS) {
        if (store->slots[i].used) {
            Account *acc = &store->slots[i].acc;
            sum_bps += progress_bps(acc->balance, acc->target);
            if (acc->target > 0 && acc->balance >= acc->target) {
                met += 1;
            }
        }
        i += 1;
    }
    long long bps = 0;
    if (accounts > 0) {
        bps = sum_bps / accounts;
    }
    printf("REPORT accounts=%d balance=%lld target=%lld met=%lld bps=%lld\n",
           accounts, total_balance, total_target, met, bps);
}

void cmd_stats(Store *store) {
    long long values[MAX_ACCOUNTS];
    int n = store_balances(store, values);
    if (n == 0) {
        printf("STATS n=0 min=0 max=0 mean=0 median=0\n");
        return;
    }
    long long total = 0;
    int i = 0;
    while (i < n) {
        total += values[i];
        i += 1;
    }
    long long mean = total / n;
    long long median = 0;
    int mid = n / 2;
    if (n % 2 == 1) {
        median = values[mid];
    } else {
        median = (values[mid - 1] + values[mid]) / 2;
    }
    printf("STATS n=%d min=%lld max=%lld mean=%lld median=%lld\n",
           n, values[0], values[n - 1], mean, median);
}
