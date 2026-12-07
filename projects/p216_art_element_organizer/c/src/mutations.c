#include "app.h"

static Result make_result(int ok, const char *message) {
    Result result;
    result.ok = ok;
    strcpy(result.message, message);
    return result;
}

Result add_asset(Store *store, const AssetFields *fields) {
    if (store_get(store, fields->asset_id) != NULL) {
        return make_result(0, "ERR DUP_ID");
    }
    if (fields->tag_count > MAX_TAGS) {
        return make_result(0, "ERR RANGE");
    }
    Asset asset;
    memset(&asset, 0, sizeof(Asset));
    strcpy(asset.asset_id, fields->asset_id);
    strcpy(asset.category, fields->category);
    asset.weight = fields->weight;
    asset.tag_count = fields->tag_count;
    for (int index = 0; index < fields->tag_count; index += 1) {
        strcpy(asset.tags[index], fields->tags[index]);
    }
    if (!store_insert(store, &asset)) {
        return make_result(0, "ERR INPUT");
    }
    char message[256];
    snprintf(message, sizeof(message), "OK ADD %s %d", fields->asset_id,
             store_count(store));
    return make_result(1, message);
}

Result update_asset(Store *store, const AssetFields *fields) {
    Asset *asset = store_get(store, fields->asset_id);
    if (asset == NULL) {
        return make_result(0, "ERR NO_ID");
    }
    if (fields->tag_count > MAX_TAGS) {
        return make_result(0, "ERR RANGE");
    }
    strcpy(asset->category, fields->category);
    asset->weight = fields->weight;
    asset->tag_count = fields->tag_count;
    for (int index = 0; index < fields->tag_count; index += 1) {
        strcpy(asset->tags[index], fields->tags[index]);
    }
    char message[256];
    snprintf(message, sizeof(message), "OK UPDATE %s", fields->asset_id);
    return make_result(1, message);
}

Result attach_tag(Store *store, const char *asset_id, const char *tag) {
    Asset *asset = store_get(store, asset_id);
    if (asset == NULL) {
        return make_result(0, "ERR NO_ID");
    }
    for (int index = 0; index < asset->tag_count; index += 1) {
        if (strcmp(asset->tags[index], tag) == 0) {
            return make_result(0, "ERR DUP_TAG");
        }
    }
    if (asset->tag_count >= MAX_TAGS) {
        return make_result(0, "ERR RANGE");
    }
    strcpy(asset->tags[asset->tag_count], tag);
    asset->tag_count += 1;
    char message[256];
    snprintf(message, sizeof(message), "OK TAG %s %s %d", asset_id, tag,
             asset->tag_count);
    return make_result(1, message);
}

Result remove_asset(Store *store, const char *asset_id) {
    if (store_get(store, asset_id) == NULL) {
        return make_result(0, "ERR NO_ID");
    }
    store_remove(store, asset_id);
    char message[256];
    snprintf(message, sizeof(message), "OK REMOVE %s %d", asset_id,
             store_count(store));
    return make_result(1, message);
}
