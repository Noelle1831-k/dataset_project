#include "common.h"

static int met_compare_risk(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

void met_report(const Registry *reg) {
    int64_t risks[SC_MAX_FILES];
    int total = 0;
    int clean = 0;
    int suspect = 0;
    int infected = 0;
    int quarantined = 0;
    int outliers = 0;
    int drifted = 0;
    int64_t sum = 0;
    for (int index = 0; index < reg->count; index += 1) {
        const DomRecord *rec = &reg->rows[index];
        risks[total] = rec->risk;
        sum += rec->risk;
        total += 1;
        if (rec->risk <= SC_CLEAN_MAX) {
            clean += 1;
        } else if (rec->risk <= SC_SUSPECT_MAX) {
            suspect += 1;
        } else {
            infected += 1;
        }
        if (rec->quarantine != 0) {
            quarantined += 1;
        }
        if (rec->risk >= SC_OUTLIER_RISK) {
            outliers += 1;
        }
        if (dom_drifted(rec)) {
            drifted += 1;
        }
    }
    printf("count=%d\n", total);
    printf("clean=%d suspect=%d infected=%d quarantined=%d\n",
           clean, suspect, infected, quarantined);
    if (total == 0) {
        printf("meanrisk=0\nmedianrisk=0\np90risk=0\nmaxrisk=0\n");
        printf("outliers=0\ndrifted=0\n");
        return;
    }
    qsort(risks, (size_t)total, sizeof(int64_t), met_compare_risk);
    int64_t mean = sum / (int64_t)total;
    int64_t median = risks[(total - 1) / 2];
    int64_t p90 = risks[(9 * (total - 1)) / 10];
    int64_t maxrisk = risks[total - 1];
    printf("meanrisk=%" PRId64 "\n", mean);
    printf("medianrisk=%" PRId64 "\n", median);
    printf("p90risk=%" PRId64 "\n", p90);
    printf("maxrisk=%" PRId64 "\n", maxrisk);
    printf("outliers=%d\n", outliers);
    printf("drifted=%d\n", drifted);
}

StatusCode met_inspect(const Registry *reg, const char *id) {
    const DomRecord *rec = reg_find_const(reg, id);
    if (rec == NULL) {
        return ST_NOT_FOUND;
    }
    printf("id=%s path=%s size=%" PRId64 " risk=%" PRId64
           " status=%s quarantine=%d digest=%s drift=%d\n",
           rec->id, rec->path, rec->size_kb, rec->risk,
           dom_status(rec), rec->quarantine, rec->digest, dom_seal(rec));
    return ST_OK;
}
