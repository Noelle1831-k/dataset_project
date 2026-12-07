#include "app.h"

static int long_cmp(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

long long median_cents(long long *amounts, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(amounts, (size_t)count, sizeof(long long), long_cmp);
    int mid = count / 2;
    if (count % 2 == 1) {
        return amounts[mid];
    }
    return (amounts[mid - 1] + amounts[mid]) / 2;
}

static int region_cmp(const void *left, const void *right) {
    const RepAgg *a = (const RepAgg *)left;
    const RepAgg *b = (const RepAgg *)right;
    if (a->amount != b->amount) {
        return a->amount > b->amount ? -1 : 1;
    }
    return strcmp(a->rep, b->rep);
}

const char *top_region(const RepAgg *region_totals, int count) {
    if (count == 0) {
        return "-";
    }
    RepAgg ordered[MAX_SALES];
    for (int i = 0; i < count && i < MAX_SALES; ++i) {
        ordered[i] = region_totals[i];
    }
    qsort(ordered, (size_t)(count < MAX_SALES ? count : MAX_SALES),
          sizeof(RepAgg), region_cmp);
    static char leader[IDENT_MAX + 1];
    snprintf(leader, sizeof(leader), "%s", ordered[0].rep);
    return leader;
}

int outlier_count(const long long *amounts, int count, long long mean) {
    if (mean <= 0) {
        return 0;
    }
    long long limit = mean * 2;
    int hits = 0;
    for (int i = 0; i < count; ++i) {
        if (amounts[i] > limit) {
            hits += 1;
        }
    }
    return hits;
}

const char *run_stats(const Ledger *ledger, char tokens[][TOKEN_MAX], int count) {
    if (arity(count) != 1) {
        return "ERR SYNTAX";
    }
    int month = 0;
    const char *code = check_month(tokens[1], true, &month);
    if (code[0] != 'O') {
        return code;
    }
    Sale *rows[MAX_SALES];
    int total_rows = select_rows(ledger, "ALL", month, "ALL", rows, MAX_SALES);
    long long total = 0;
    long long units = 0;
    long long amounts[MAX_SALES];
    RepAgg regions[MAX_SALES];
    int region_count = 0;
    for (int i = 0; i < total_rows; ++i) {
        const Sale *rec = rows[i];
        total += rec->amount;
        units += rec->units;
        amounts[i] = rec->amount;
        int pos = 0;
        while (pos < region_count && strcmp(regions[pos].rep, rec->region) != 0) {
            pos += 1;
        }
        if (pos == region_count) {
            snprintf(regions[pos].rep, IDENT_MAX + 1, "%s", rec->region);
            regions[pos].amount = 0;
            regions[pos].units = 0;
            region_count += 1;
        }
        regions[pos].amount += rec->amount;
    }
    if (total_rows == 0) {
        return "STATS count=0 total=0 units=0 mean=0 median=0 max=0 min=0 regions=0 top=- outliers=0";
    }
    long long mean = total / total_rows;
    long long med = median_cents(amounts, total_rows);
    qsort(amounts, (size_t)total_rows, sizeof(long long), long_cmp);
    long long high = amounts[total_rows - 1];
    long long low = amounts[0];
    int outliers = outlier_count(amounts, total_rows, mean);
    const char *leader = top_region(regions, region_count);
    static char output[512];
    snprintf(output, sizeof(output),
             "STATS count=%d total=%lld units=%lld mean=%lld median=%lld "
             "max=%lld min=%lld regions=%d top=%s outliers=%d",
             total_rows, total, units, mean, med, high, low, region_count,
             leader, outliers);
    return output;
}
