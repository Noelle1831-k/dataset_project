#include "app.h"

static void order_by_severity(Lesion **items, int n) {
    int i = 0;
    while (i < n) {
        int j = i + 1;
        while (j < n) {
            int swap = 0;
            if (items[j]->sev_bp > items[i]->sev_bp) {
                swap = 1;
            } else if (items[j]->sev_bp == items[i]->sev_bp) {
                if (strcmp(items[j]->lid, items[i]->lid) < 0) {
                    swap = 1;
                }
            }
            if (swap) {
                Lesion *tmp = items[j];
                items[j] = items[i];
                items[i] = tmp;
            }
            j += 1;
        }
        i += 1;
    }
}

int cmd_query(Store *store, char toks[][TOKEN_MAX], int nargs) {
    Lesion *items[MAX_LESIONS];
    int total = 0;
    int i = 0;
    if (nargs != 1) {
        printf("ERR ARG\n");
        return 1;
    }
    if (find_study(store, toks[0]) == NULL) {
        printf("ERR NO_STUDY\n");
        return 1;
    }
    total = lesions_of(store, toks[0], items, MAX_LESIONS);
    if (total == 0) {
        printf("QUERY %s EMPTY\n", toks[0]);
        return 0;
    }
    order_by_severity(items, total);
    while (i < total) {
        printf("LESION %s %d %s\n", items[i]->lid, items[i]->sev_bp, tier_of(items[i]->sev_bp));
        i += 1;
    }
    return 0;
}

int match_field(const Lesion *lesion, const char *field, int value) {
    if (strcmp(field, "area") == 0) {
        return lesion->area == value;
    }
    if (strcmp(field, "contrast") == 0) {
        return lesion->contrast == value;
    }
    if (strcmp(field, "margin") == 0) {
        return lesion->margin == value;
    }
    if (strcmp(field, "count") == 0) {
        return lesion->count == value;
    }
    return 0;
}

int scan(Store *store, const char *field, int value) {
    int hits = 0;
    int i = 0;
    while (i < store->lesion_count) {
        if (match_field(&store->lesions[i], field, value)) {
            hits += 1;
        }
        i += 1;
    }
    return hits;
}

int region_count(Store *store, const char *region) {
    int total = 0;
    int i = 0;
    while (i < store->study_count) {
        if (strcmp(store->studies[i].region, region) == 0) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

int parse_rank_args(char toks[][TOKEN_MAX], int nargs, int *out) {
    int k = 0;
    if (nargs != 1) {
        return 0;
    }
    if (!parse_int(toks[0], &k)) {
        return 0;
    }
    if (k < 1) {
        return 0;
    }
    *out = k;
    return 1;
}
