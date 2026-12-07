#include "common.h"

static const char *const DOM_KINDS[] = {
    "HOST", "SERVER", "NETWORK", "IDENTITY", "DATA"
};

static const char *const DOM_STATUSES[] = {
    "SAFE", "WATCH", "ALERT"
};

static void dom_upper(const char *raw, char out[], size_t cap)
{
    size_t index;
    size_t length = strlen(raw);
    if (length >= cap) {
        length = cap - 1;
    }
    for (index = 0; index < length; index += 1) {
        out[index] = (char)toupper((unsigned char)raw[index]);
    }
    out[length] = '\0';
}

StatusCode dom_normalize_kind(const char *raw, char out[KIND_MAX])
{
    char value[KIND_MAX];
    int index;
    dom_upper(raw, value, sizeof(value));
    for (index = 0; index < 5; index += 1) {
        if (strcmp(value, DOM_KINDS[index]) == 0) {
            strcpy(out, value);
            return ST_OK;
        }
    }
    return ST_VALUE;
}

StatusCode dom_parse_status(const char *raw, char out[STATUS_MAX])
{
    char value[STATUS_MAX];
    int index;
    dom_upper(raw, value, sizeof(value));
    for (index = 0; index < 3; index += 1) {
        if (strcmp(value, DOM_STATUSES[index]) == 0) {
            strcpy(out, value);
            return ST_OK;
        }
    }
    return ST_VALUE;
}

StatusCode dom_build_asset(const char *asset_id, const char *kind,
                           int64_t criticality, int64_t exposure, int64_t threat,
                           Asset *out)
{
    Asset asset;
    memset(&asset, 0, sizeof(asset));
    if (strlen(asset_id) >= ID_MAX || strlen(kind) >= KIND_MAX) {
        return ST_SYNTAX;
    }
    strcpy(asset.asset_id, asset_id);
    strcpy(asset.kind, kind);
    asset.criticality = criticality;
    asset.exposure = exposure;
    asset.threat = threat;
    if (!dom_invariant_ok(&asset)) {
        return ST_VALUE;
    }
    *out = asset;
    return ST_OK;
}

bool dom_invariant_ok(const Asset *asset)
{
    char normalized[KIND_MAX];
    if (dom_normalize_kind(asset->kind, normalized) != ST_OK) {
        return false;
    }
    if (asset->criticality < 1 || asset->criticality > 5) {
        return false;
    }
    if (asset->exposure < 0 || asset->exposure > 10000) {
        return false;
    }
    if (asset->threat < 0 || asset->threat > 100) {
        return false;
    }
    return true;
}

int64_t dom_risk(const Asset *asset)
{
    int64_t score = asset->criticality * 900 + asset->exposure / 2 + asset->threat * 15;
    return score < 10000 ? score : 10000;
}

void dom_classify(int64_t score, char out[STATUS_MAX])
{
    if (score >= 7000) {
        strcpy(out, "ALERT");
    } else if (score >= 4000) {
        strcpy(out, "WATCH");
    } else {
        strcpy(out, "SAFE");
    }
}

void dom_status_of(const Asset *asset, char out[STATUS_MAX])
{
    dom_classify(dom_risk(asset), out);
}
