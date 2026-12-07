#include "app.h"

void store_init(Store *store) {
    store->assets = NULL;
    store->asset_count = 0;
    store->asset_cap = 0;
    store->alerts = NULL;
    store->alert_count = 0;
    store->alert_cap = 0;
    store->next_alert_id = 1;
}

void store_free(Store *store) {
    free(store->assets);
    free(store->alerts);
    store->assets = NULL;
    store->alerts = NULL;
    store->asset_count = 0;
    store->asset_cap = 0;
    store->alert_count = 0;
    store->alert_cap = 0;
}

Asset asset_create(int asset_id, const char *name, const char *kind,
                   long long risk, long long baseline_hash) {
    Asset asset;
    memset(&asset, 0, sizeof(asset));
    asset.asset_id = asset_id;
    strncpy(asset.name, name, NAME_SIZE - 1);
    asset.name[NAME_SIZE - 1] = '\0';
    strncpy(asset.kind, kind, KIND_SIZE - 1);
    asset.kind[KIND_SIZE - 1] = '\0';
    asset.risk = risk;
    asset.baseline_hash = baseline_hash;
    asset.last_hash = baseline_hash;
    return asset;
}

Asset *store_find(Store *store, int asset_id) {
    size_t index;
    for (index = 0; index < store->asset_count; index += 1) {
        if (store->assets[index].asset_id == asset_id) {
            return &store->assets[index];
        }
    }
    return NULL;
}

const Asset *store_find_const(const Store *store, int asset_id) {
    size_t index;
    for (index = 0; index < store->asset_count; index += 1) {
        if (store->assets[index].asset_id == asset_id) {
            return &store->assets[index];
        }
    }
    return NULL;
}

static bool grow_assets(Store *store) {
    if (store->asset_count < store->asset_cap) {
        return true;
    }
    size_t next = store->asset_cap == 0 ? 8 : store->asset_cap * 2;
    Asset *grown = (Asset *)realloc(store->assets, next * sizeof(Asset));
    if (grown == NULL) {
        return false;
    }
    store->assets = grown;
    store->asset_cap = next;
    return true;
}

bool store_add(Store *store, const Asset *asset) {
    if (!grow_assets(store)) {
        return false;
    }
    store->assets[store->asset_count] = *asset;
    store->asset_count += 1;
    return true;
}

bool store_remove(Store *store, int asset_id) {
    size_t index;
    for (index = 0; index < store->asset_count; index += 1) {
        if (store->assets[index].asset_id == asset_id) {
            if (index + 1 < store->asset_count) {
                memmove(&store->assets[index], &store->assets[index + 1],
                        (store->asset_count - index - 1) * sizeof(Asset));
            }
            store->asset_count -= 1;
            return true;
        }
    }
    return false;
}

static bool grow_alerts(Store *store) {
    if (store->alert_count < store->alert_cap) {
        return true;
    }
    size_t next = store->alert_cap == 0 ? 8 : store->alert_cap * 2;
    Alert *grown = (Alert *)realloc(store->alerts, next * sizeof(Alert));
    if (grown == NULL) {
        return false;
    }
    store->alerts = grown;
    store->alert_cap = next;
    return true;
}

void store_add_alert(Store *store, int asset_id, const char *kind,
                     long long severity, const char *detail) {
    Alert alert;
    if (!grow_alerts(store)) {
        return;
    }
    memset(&alert, 0, sizeof(alert));
    alert.alert_id = store->next_alert_id;
    alert.asset_id = asset_id;
    strncpy(alert.kind, kind, ALERT_KIND_SIZE - 1);
    alert.kind[ALERT_KIND_SIZE - 1] = '\0';
    alert.severity = severity;
    strncpy(alert.detail, detail, DETAIL_SIZE - 1);
    alert.detail[DETAIL_SIZE - 1] = '\0';
    store->alerts[store->alert_count] = alert;
    store->alert_count += 1;
    store->next_alert_id += 1;
}

size_t store_asset_count(const Store *store) {
    return store->asset_count;
}
