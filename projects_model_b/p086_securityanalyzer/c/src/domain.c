#include "common.h"

void dom_asset_init(Asset *asset, const char *id, const char *host, int64_t crit) {
    memset(asset, 0, sizeof(Asset));
    size_t id_len = strlen(id);
    size_t host_len = strlen(host);
    memcpy(asset->id, id, id_len < ID_LEN ? id_len : ID_LEN - 1);
    memcpy(asset->host, host, host_len < ID_LEN ? host_len : ID_LEN - 1);
    asset->crit = crit;
}

void dom_asset_free(Asset *asset) {
    free(asset->findings);
    asset->findings = NULL;
    asset->count = 0;
    asset->cap = 0;
}

Finding *dom_asset_find(Asset *asset, const char *cve) {
    for (int i = 0; i < asset->count; i++) {
        if (strcmp(asset->findings[i].cve, cve) == 0) {
            return &asset->findings[i];
        }
    }
    return NULL;
}

bool dom_asset_insert(Asset *asset, const char *cve, const char *sev, int64_t cvss) {
    if (asset->count >= asset->cap) {
        int next = asset->cap > 0 ? asset->cap * 2 : 4;
        Finding *grown = realloc(asset->findings, sizeof(Finding) * (size_t)next);
        if (grown == NULL) {
            return false;
        }
        asset->findings = grown;
        asset->cap = next;
    }
    Finding *finding = &asset->findings[asset->count++];
    memcpy(finding->asset_id, asset->id, strlen(asset->id) + 1);
    memcpy(finding->cve, cve, strlen(cve) + 1);
    memcpy(finding->sev, sev, strlen(sev) + 1);
    finding->cvss = cvss;
    finding->open = true;
    return true;
}

bool dom_asset_erase(Asset *asset, const char *cve) {
    for (int i = 0; i < asset->count; i++) {
        if (strcmp(asset->findings[i].cve, cve) == 0) {
            for (int j = i; j < asset->count - 1; j++) {
                asset->findings[j] = asset->findings[j + 1];
            }
            asset->count--;
            return true;
        }
    }
    return false;
}

int64_t dom_weight(const char *sev) {
    if (strcmp(sev, "LOW") == 0) {
        return 20;
    }
    if (strcmp(sev, "MED") == 0) {
        return 45;
    }
    if (strcmp(sev, "HIGH") == 0) {
        return 75;
    }
    return 100;
}

int64_t dom_finding_risk(const Finding *finding) {
    return (finding->cvss * dom_weight(finding->sev)) / 100;
}

int dom_asset_open(const Asset *asset) {
    int open_count = 0;
    for (int i = 0; i < asset->count; i++) {
        if (asset->findings[i].open) {
            open_count++;
        }
    }
    return open_count;
}

int dom_asset_closed(const Asset *asset) {
    return asset->count - dom_asset_open(asset);
}

int64_t dom_asset_risk(const Asset *asset) {
    int64_t total = 0;
    for (int i = 0; i < asset->count; i++) {
        if (asset->findings[i].open) {
            total += dom_finding_risk(&asset->findings[i]);
        }
    }
    return total;
}

int64_t dom_asset_posture(const Asset *asset) {
    int64_t risk = dom_asset_risk(asset);
    return risk >= 100 ? 0 : 100 - risk;
}

const char *dom_top_severity(const Asset *asset) {
    const char *best = NULL;
    int64_t best_weight = -1;
    for (int i = 0; i < asset->count; i++) {
        if (!asset->findings[i].open) {
            continue;
        }
        int64_t weight = dom_weight(asset->findings[i].sev);
        if (weight > best_weight) {
            best_weight = weight;
            best = asset->findings[i].sev;
        }
    }
    return best != NULL ? best : "NONE";
}
