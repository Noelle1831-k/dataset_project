#include "common.h"

static int cmp_finding(const void *left, const void *right) {
    const Finding *a = (const Finding *)left;
    const Finding *b = (const Finding *)right;
    if (a->cvss != b->cvss) {
        return a->cvss > b->cvss ? -1 : 1;
    }
    int64_t wa = dom_weight(a->sev);
    int64_t wb = dom_weight(b->sev);
    if (wa != wb) {
        return wa > wb ? -1 : 1;
    }
    int by_cve = strcmp(a->cve, b->cve);
    if (by_cve != 0) {
        return by_cve;
    }
    return strcmp(a->asset_id, b->asset_id);
}

static int cmp_rank(const void *left, const void *right) {
    const RankRef *a = (const RankRef *)left;
    const RankRef *b = (const RankRef *)right;
    if (a->risk != b->risk) {
        return a->risk > b->risk ? -1 : 1;
    }
    if (a->open != b->open) {
        return a->open > b->open ? -1 : 1;
    }
    return strcmp(a->asset->id, b->asset->id);
}

int srch_collect(const Registry *reg, Finding **rows) {
    int total = reg_count_findings(reg);
    *rows = NULL;
    if (total == 0) {
        return 0;
    }
    Finding *buf = malloc(sizeof(Finding) * (size_t)total);
    if (buf == NULL) {
        return 0;
    }
    int filled = 0;
    for (int i = 0; i < reg->count; i++) {
        const Asset *asset = &reg->assets[i];
        for (int j = 0; j < asset->count; j++) {
            buf[filled++] = asset->findings[j];
        }
    }
    *rows = buf;
    return filled;
}

int srch_filter(const Registry *reg, const Query *query, Finding **rows) {
    Finding *all = NULL;
    int total = srch_collect(reg, &all);
    *rows = NULL;
    if (total == 0) {
        return 0;
    }
    Finding *buf = malloc(sizeof(Finding) * (size_t)total);
    if (buf == NULL) {
        free(all);
        return 0;
    }
    int kept = 0;
    for (int i = 0; i < total; i++) {
        const Finding *row = &all[i];
        if (query->sev[0] != '\0' && strcmp(row->sev, query->sev) != 0) {
            continue;
        }
        if (query->asset_id[0] != '\0' && strcmp(row->asset_id, query->asset_id) != 0) {
            continue;
        }
        if (query->status == 0 && !row->open) {
            continue;
        }
        if (query->status == 1 && row->open) {
            continue;
        }
        if (query->has_cvss && row->cvss < query->cvss_min) {
            continue;
        }
        buf[kept++] = *row;
    }
    free(all);
    if (kept == 0) {
        free(buf);
        return 0;
    }
    qsort(buf, (size_t)kept, sizeof(Finding), cmp_finding);
    *rows = buf;
    return kept;
}

void srch_leaderboard(const Registry *reg, int64_t limit, RankRef **ranks, int *count) {
    int total = reg->count;
    RankRef *buf = NULL;
    if (total > 0) {
        buf = malloc(sizeof(RankRef) * (size_t)total);
    }
    if (buf == NULL) {
        *ranks = NULL;
        *count = 0;
        return;
    }
    for (int i = 0; i < total; i++) {
        const Asset *asset = &reg->assets[i];
        buf[i].asset = asset;
        buf[i].risk = dom_asset_risk(asset);
        buf[i].open = dom_asset_open(asset);
    }
    qsort(buf, (size_t)total, sizeof(RankRef), cmp_rank);
    if (limit < total) {
        total = (int)limit;
    }
    *ranks = buf;
    *count = total;
}

void srch_totals(const Finding *rows, int count, int64_t *open_count, int64_t *risk_sum) {
    *open_count = 0;
    *risk_sum = 0;
    for (int i = 0; i < count; i++) {
        *risk_sum += dom_finding_risk(&rows[i]);
        if (rows[i].open) {
            (*open_count)++;
        }
    }
}
