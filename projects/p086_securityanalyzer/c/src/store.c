#include "app.h"

void store_init(Store *store) {
    store->asset_count = 0;
    store->vuln_count = 0;
}

Asset *store_asset(Store *store, const char *aid) {
    for (int i = 0; i < store->asset_count; i += 1) {
        if (strcmp(store->assets[i].aid, aid) == 0) {
            return &store->assets[i];
        }
    }
    return NULL;
}

Vuln *store_vuln(Store *store, const char *vid) {
    for (int i = 0; i < store->vuln_count; i += 1) {
        if (strcmp(store->vulns[i].vid, vid) == 0) {
            return &store->vulns[i];
        }
    }
    return NULL;
}

int store_add_asset(Store *store, const Asset *asset) {
    if (store->asset_count >= MAX_ASSETS) {
        return 0;
    }
    if (store_asset(store, asset->aid) != NULL) {
        return 0;
    }
    store->assets[store->asset_count] = *asset;
    store->asset_count += 1;
    return 1;
}

int store_add_vuln(Store *store, const Vuln *vuln) {
    if (store->vuln_count >= MAX_VULNS) {
        return 0;
    }
    if (store_vuln(store, vuln->vid) != NULL) {
        return 0;
    }
    store->vulns[store->vuln_count] = *vuln;
    store->vuln_count += 1;
    return 1;
}

int store_drop_asset(Store *store, const char *aid) {
    for (int i = 0; i < store->asset_count; i += 1) {
        if (strcmp(store->assets[i].aid, aid) == 0) {
            for (int j = i; j < store->asset_count - 1; j += 1) {
                store->assets[j] = store->assets[j + 1];
            }
            store->asset_count -= 1;
            return 1;
        }
    }
    return 0;
}

int store_drop_vuln(Store *store, const char *vid) {
    for (int i = 0; i < store->vuln_count; i += 1) {
        if (strcmp(store->vulns[i].vid, vid) == 0) {
            for (int j = i; j < store->vuln_count - 1; j += 1) {
                store->vulns[j] = store->vulns[j + 1];
            }
            store->vuln_count -= 1;
            return 1;
        }
    }
    return 0;
}
