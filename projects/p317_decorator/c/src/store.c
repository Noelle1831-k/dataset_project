#include "app.h"

static void ensure_assets(Store *store, int needed) {
    if (needed <= store->asset_capacity) {
        return;
    }
    int capacity = store->asset_capacity == 0 ? 8 : store->asset_capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    Asset *grown = (Asset *)realloc(store->assets, (size_t)capacity * sizeof(Asset));
    if (grown == NULL) {
        return;
    }
    store->assets = grown;
    store->asset_capacity = capacity;
}

static void ensure_decos(Store *store, int needed) {
    if (needed <= store->deco_capacity) {
        return;
    }
    int capacity = store->deco_capacity == 0 ? 16 : store->deco_capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    Deco *grown = (Deco *)realloc(store->decos, (size_t)capacity * sizeof(Deco));
    if (grown == NULL) {
        return;
    }
    store->decos = grown;
    store->deco_capacity = capacity;
}

void store_init(Store *store) {
    store->assets = NULL;
    store->decos = NULL;
    store->asset_count = 0;
    store->asset_capacity = 0;
    store->deco_count = 0;
    store->deco_capacity = 0;
}

void store_free(Store *store) {
    free(store->assets);
    free(store->decos);
    store->assets = NULL;
    store->decos = NULL;
    store->asset_count = 0;
    store->asset_capacity = 0;
    store->deco_count = 0;
    store->deco_capacity = 0;
}

static Asset *asset_lookup(const Store *store, const char *id) {
    for (int i = 0; i < store->asset_count; ++i) {
        if (strcmp(store->assets[i].id, id) == 0) {
            return &store->assets[i];
        }
    }
    return NULL;
}

Asset *store_find_asset(Store *store, const char *id) {
    return asset_lookup(store, id);
}

int store_find_deco(const Store *store, const char *id) {
    for (int i = 0; i < store->deco_count; ++i) {
        if (strcmp(store->decos[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int store_add_asset(Store *store, const Asset *asset) {
    ensure_assets(store, store->asset_count + 1);
    Asset *slot = &store->assets[store->asset_count];
    snprintf(slot->id, ID_BUFFER, "%s", asset->id);
    snprintf(slot->kind, KIND_BUFFER, "%s", asset->kind);
    snprintf(slot->color, COLOR_BUFFER, "%s", asset->color);
    slot->w = asset->w;
    slot->h = asset->h;
    store->asset_count += 1;
    return asset->w * asset->h;
}

int store_add_deco(Store *store, const Deco *deco) {
    ensure_decos(store, store->deco_count + 1);
    Deco *slot = &store->decos[store->deco_count];
    snprintf(slot->id, ID_BUFFER, "%s", deco->id);
    snprintf(slot->asset, ID_BUFFER, "%s", deco->asset);
    slot->x = deco->x;
    slot->y = deco->y;
    slot->scale = deco->scale;
    store->deco_count += 1;
    Asset *asset = asset_lookup(store, slot->asset);
    return footprint_width(asset, slot) * footprint_height(asset, slot);
}

void store_move_deco(Store *store, int index, int x, int y) {
    store->decos[index].x = x;
    store->decos[index].y = y;
}

int store_scale_deco(Store *store, int index, int scale) {
    Deco *deco = &store->decos[index];
    deco->scale = scale;
    Asset *asset = asset_lookup(store, deco->asset);
    return footprint_width(asset, deco) * footprint_height(asset, deco);
}

void store_delete_deco(Store *store, int index) {
    for (int i = index; i + 1 < store->deco_count; ++i) {
        store->decos[i] = store->decos[i + 1];
    }
    store->deco_count -= 1;
}

int footprint_width(const Asset *asset, const Deco *deco) {
    return asset->w * deco->scale;
}

int footprint_height(const Asset *asset, const Deco *deco) {
    return asset->h * deco->scale;
}

int deco_area(const Asset *asset, const Deco *deco) {
    return footprint_width(asset, deco) * footprint_height(asset, deco);
}

bool intersects(const Asset *asset, const Deco *deco, int x1, int y1, int x2, int y2) {
    int right = deco->x + footprint_width(asset, deco) - 1;
    int bottom = deco->y + footprint_height(asset, deco) - 1;
    return deco->x <= x2 && right >= x1 && deco->y <= y2 && bottom >= y1;
}

static int compare_id(const void *left, const void *right) {
    const DecoRecord *a = (const DecoRecord *)left;
    const DecoRecord *b = (const DecoRecord *)right;
    return strcmp(a->id, b->id);
}

DecoRecord *store_records(const Store *store, int *count) {
    *count = store->deco_count;
    DecoRecord *records = NULL;
    if (store->deco_count > 0) {
        records = (DecoRecord *)malloc((size_t)store->deco_count * sizeof(DecoRecord));
    }
    for (int i = 0; i < store->deco_count; ++i) {
        const Deco *deco = &store->decos[i];
        const Asset *asset = asset_lookup(store, deco->asset);
        DecoRecord *record = &records[i];
        snprintf(record->id, ID_BUFFER, "%s", deco->id);
        snprintf(record->asset, ID_BUFFER, "%s", deco->asset);
        snprintf(record->kind, KIND_BUFFER, "%s", asset->kind);
        snprintf(record->color, COLOR_BUFFER, "%s", asset->color);
        record->x = deco->x;
        record->y = deco->y;
        record->scale = deco->scale;
        record->area = footprint_width(asset, deco) * footprint_height(asset, deco);
    }
    qsort(records, (size_t)store->deco_count, sizeof(DecoRecord), compare_id);
    return records;
}

Snapshot store_snapshot(const Store *store) {
    Snapshot snap;
    snap.assets = NULL;
    snap.decos = NULL;
    snap.asset_count = store->asset_count;
    snap.deco_count = store->deco_count;
    if (store->asset_count > 0) {
        snap.assets = (Asset *)malloc((size_t)store->asset_count * sizeof(Asset));
        memcpy(snap.assets, store->assets, (size_t)store->asset_count * sizeof(Asset));
    }
    if (store->deco_count > 0) {
        snap.decos = (Deco *)malloc((size_t)store->deco_count * sizeof(Deco));
        memcpy(snap.decos, store->decos, (size_t)store->deco_count * sizeof(Deco));
    }
    return snap;
}

void snapshot_free(Snapshot *snap) {
    free(snap->assets);
    free(snap->decos);
    snap->assets = NULL;
    snap->decos = NULL;
    snap->asset_count = 0;
    snap->deco_count = 0;
}

void store_restore(Store *store, const Snapshot *snap) {
    free(store->assets);
    free(store->decos);
    store->assets = NULL;
    store->decos = NULL;
    store->asset_count = snap->asset_count;
    store->deco_count = snap->deco_count;
    store->asset_capacity = snap->asset_count;
    store->deco_capacity = snap->deco_count;
    if (snap->asset_count > 0) {
        store->assets = (Asset *)malloc((size_t)snap->asset_count * sizeof(Asset));
        memcpy(store->assets, snap->assets, (size_t)snap->asset_count * sizeof(Asset));
    }
    if (snap->deco_count > 0) {
        store->decos = (Deco *)malloc((size_t)snap->deco_count * sizeof(Deco));
        memcpy(store->decos, snap->decos, (size_t)snap->deco_count * sizeof(Deco));
    }
}
