#include "app.h"

long long asset_score(Store *store, const Asset *asset) {
    long long raw = 0;
    for (int i = 0; i < store->vuln_count; i += 1) {
        Vuln *vuln = &store->vulns[i];
        if (strcmp(vuln->aid, asset->aid) != 0) {
            continue;
        }
        if (vuln->patched == 1) {
            continue;
        }
        raw += (long long)vuln->severity * vuln->score_bp * asset->tier;
    }
    return raw / 1000;
}

void asset_scores(Store *store, long long scores[]) {
    for (int i = 0; i < store->asset_count; i += 1) {
        scores[i] = asset_score(store, &store->assets[i]);
    }
}

void rank_assets(Store *store, int k) {
    long long scores[MAX_ASSETS];
    int order[MAX_ASSETS];
    int total = store->asset_count;
    asset_scores(store, scores);
    for (int i = 0; i < total; i += 1) {
        order[i] = i;
    }
    for (int i = 1; i < total; i += 1) {
        int key = order[i];
        int j = i - 1;
        while (j >= 0) {
            long long other = scores[order[j]];
            long long current = scores[key];
            int cmp = 0;
            if (other != current) {
                cmp = (other < current) ? 1 : -1;
            } else {
                cmp = strcmp(store->assets[order[j]].aid, store->assets[key].aid);
            }
            if (cmp <= 0) {
                break;
            }
            order[j + 1] = order[j];
            j -= 1;
        }
        order[j + 1] = key;
    }
    int limit = k;
    if (limit > total) {
        limit = total;
    }
    for (int pos = 0; pos < limit; pos += 1) {
        int idx = order[pos];
        printf("RANK %d %s %lld\n", pos + 1, store->assets[idx].aid, scores[idx]);
    }
    printf("END %d\n", limit);
}
