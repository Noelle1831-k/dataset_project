#include "common.h"

int64_t met_percentile90(const int64_t *scores, int n) {
    if (n <= 0) return 0;
    int64_t ordered[REG_CAP];
    for (int i = 0; i < n; ++i) ordered[i] = scores[i];
    for (int i = 1; i < n; ++i) {
        int64_t value = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > value) {
            ordered[j + 1] = ordered[j];
            j -= 1;
        }
        ordered[j + 1] = value;
    }
    int index = (9 * n + 9) / 10 - 1;
    if (index < 0) index = 0;
    return ordered[index];
}

static bool vault_seen(const Registry *reg, int upto, const char *vault) {
    for (int i = 0; i < upto; ++i) {
        if (strcmp(reg->entries[i].vault, vault) == 0) return true;
    }
    return false;
}

void met_render_report(const Registry *reg, int64_t top, Lines *out) {
    int64_t scores[REG_CAP];
    int64_t total = 0, strong = 0, good = 0, fair = 0, weak = 0, critical = 0;
    int vaults = 0;
    out->count = 0;
    for (int i = 0; i < reg->count; ++i) {
        const Entry *entry = &reg->entries[i];
        scores[i] = entry->strength;
        total += entry->strength;
        if (!vault_seen(reg, i, entry->vault)) vaults += 1;
        if (strcmp(entry->grade, "STRONG") == 0) strong++;
        else if (strcmp(entry->grade, "GOOD") == 0) good++;
        else if (strcmp(entry->grade, "FAIR") == 0) fair++;
        else if (strcmp(entry->grade, "WEAK") == 0) weak++;
        else critical++;
    }
    int count = reg->count;
    int64_t mean = count ? total / count : 0;
    int64_t median = 0;
    if (count == 1) median = scores[0];
    else if (count > 1) {
        int64_t ordered[REG_CAP];
        for (int i = 0; i < count; ++i) ordered[i] = scores[i];
        for (int i = 1; i < count; ++i) {
            int64_t value = ordered[i];
            int j = i - 1;
            while (j >= 0 && ordered[j] > value) {
                ordered[j + 1] = ordered[j];
                j -= 1;
            }
            ordered[j + 1] = value;
        }
        if (count % 2 == 1) median = ordered[count / 2];
        else median = (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
    }
    snprintf(out->text[0], LINE_CAP,
             "REPORT total=%d vaults=%d mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " strong=%" PRId64 " good=%" PRId64
             " fair=%" PRId64 " weak=%" PRId64 " critical=%" PRId64,
             count, vaults, mean, median, met_percentile90(scores, count),
             strong, good, fair, weak, critical);
    out->count = 1;
    const Entry *ranked[20];
    int ranked_count = srch_top_entries(reg, top, ranked, 20);
    if (ranked_count == 0) {
        snprintf(out->text[1], LINE_CAP, "TOP NONE");
        out->count = 2;
        return;
    }
    for (int i = 0; i < ranked_count; ++i) {
        snprintf(out->text[out->count], LINE_CAP,
                 "TOP id=%s strength=%" PRId64 " grade=%s",
                 ranked[i]->ident, ranked[i]->strength, ranked[i]->grade);
        out->count += 1;
    }
}
