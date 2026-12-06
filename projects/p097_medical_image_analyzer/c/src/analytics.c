#include "app.h"

int mean_bp(Lesion **items, int n) {
    long long total = 0;
    int i = 0;
    if (n <= 0) {
        return 0;
    }
    while (i < n) {
        total += items[i]->sev_bp;
        i += 1;
    }
    return (int)(total / (long long)n);
}

int median_bp(Lesion **items, int n) {
    int values[MAX_LESIONS];
    int i = 0;
    int mid = 0;
    if (n <= 0) {
        return 0;
    }
    while (i < n) {
        values[i] = items[i]->sev_bp;
        i += 1;
    }
    i = 0;
    while (i < n) {
        int j = i + 1;
        while (j < n) {
            if (values[j] < values[i]) {
                int tmp = values[j];
                values[j] = values[i];
                values[i] = tmp;
            }
            j += 1;
        }
        i += 1;
    }
    mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return (int)(((long long)values[mid - 1] + values[mid]) / 2);
}

int count_critical(Lesion **items, int n) {
    int total = 0;
    int i = 0;
    while (i < n) {
        if (items[i]->sev_bp >= 8000) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

int count_malignant(Lesion **items, int n) {
    int total = 0;
    int i = 0;
    while (i < n) {
        if (items[i]->malignant == 1) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

void extremes(Lesion **items, int n, int *high, int *low) {
    int i = 0;
    if (n <= 0) {
        *high = 0;
        *low = 0;
        return;
    }
    *high = items[0]->sev_bp;
    *low = items[0]->sev_bp;
    while (i < n) {
        if (items[i]->sev_bp > *high) {
            *high = items[i]->sev_bp;
        }
        if (items[i]->sev_bp < *low) {
            *low = items[i]->sev_bp;
        }
        i += 1;
    }
}

void top_region(Store *store, char *out_region, int *out_count) {
    int i = 0;
    *out_count = 0;
    copy_id(out_region, "NONE");
    while (i < store->study_count) {
        int n = region_count(store, store->studies[i].region);
        if (n > *out_count) {
            *out_count = n;
            copy_id(out_region, store->studies[i].region);
        } else if (n == *out_count && *out_count > 0) {
            if (strcmp(store->studies[i].region, out_region) < 0) {
                copy_id(out_region, store->studies[i].region);
            }
        }
        i += 1;
    }
}

int cmd_stats(Store *store, char toks[][TOKEN_MAX], int nargs) {
    Lesion *refs[MAX_LESIONS];
    int total = 0;
    int high = 0;
    int low = 0;
    char region[ID_MAX];
    int region_n = 0;
    (void)toks;
    if (nargs != 0) {
        printf("ERR ARG\n");
        return 1;
    }
    total = all_lesions(store, refs, MAX_LESIONS);
    extremes(refs, total, &high, &low);
    top_region(store, region, &region_n);
    printf("STUDIES %d\n", store->study_count);
    printf("LESIONS %d\n", store->lesion_count);
    printf("CRITICAL %d\n", count_critical(refs, total));
    printf("MALIGNANT %d\n", count_malignant(refs, total));
    printf("MEAN_SEV %d\n", mean_bp(refs, total));
    printf("MEDIAN_SEV %d\n", median_bp(refs, total));
    printf("MAX_SEV %d\n", high);
    printf("MIN_SEV %d\n", low);
    printf("TOP_REGION %s %d\n", region, region_n);
    return 0;
}

int cmd_report(Store *store, char toks[][TOKEN_MAX], int nargs) {
    Study *study;
    Lesion *refs[MAX_LESIONS];
    int total = 0;
    int high = 0;
    int low = 0;
    if (nargs != 1) {
        printf("ERR ARG\n");
        return 1;
    }
    study = find_study(store, toks[0]);
    if (study == NULL) {
        printf("ERR NO_STUDY\n");
        return 1;
    }
    total = lesions_of(store, toks[0], refs, MAX_LESIONS);
    extremes(refs, total, &high, &low);
    printf("REPORT %s %s %s\n", toks[0], study->modality, study->region);
    printf("  LEGIONS %d\n", total);
    printf("  CRITICAL %d\n", count_critical(refs, total));
    printf("  MALIGNANT %d\n", count_malignant(refs, total));
    printf("  MEAN %d\n", mean_bp(refs, total));
    printf("  MAX %d\n", high);
    printf("  RISK %s\n", worst_tier(refs, total));
    return 0;
}
