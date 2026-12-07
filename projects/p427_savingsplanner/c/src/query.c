#include "app.h"

static int prefix_match(const char *acc_id, const char *prefix) {
    size_t width = strlen(prefix);
    if (strcmp(prefix, "-") == 0) {
        return 1;
    }
    if (width > strlen(acc_id)) {
        return 0;
    }
    return strncmp(acc_id, prefix, width) == 0;
}

void cmd_query(Store *store, const char *prefix) {
    Account *all[MAX_ACCOUNTS];
    Account *matched[MAX_ACCOUNTS];
    int total = store_snapshot(store, all);
    int count = 0;
    int i = 0;
    while (i < total) {
        if (prefix_match(all[i]->id, prefix)) {
            matched[count] = all[i];
            count += 1;
        }
        i += 1;
    }
    printf("QLIST %d\n", count);
    i = 0;
    while (i < count) {
        Account *acc = matched[i];
        long long bps = progress_bps(acc->balance, acc->target);
        printf("Q %s %lld %lld %lld\n", acc->id, acc->balance,
               acc->target, bps);
        i += 1;
    }
}
