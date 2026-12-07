#include "app.h"

long long integer_mean(const long long *values, int n) {
    if (n <= 0) {
        return 0;
    }
    long long total = 0;
    for (int i = 0; i < n; i += 1) {
        total += values[i];
    }
    return total / (long long)n;
}

long long integer_median(const long long *values, int n) {
    if (n <= 0) {
        return 0;
    }
    long long *ordered = (long long *)malloc(sizeof(long long) * (size_t)n);
    if (ordered == NULL) {
        return 0;
    }
    for (int i = 0; i < n; i += 1) {
        ordered[i] = values[i];
    }
    for (int i = 1; i < n; i += 1) {
        long long key = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > key) {
            ordered[j + 1] = ordered[j];
            j -= 1;
        }
        ordered[j + 1] = key;
    }
    int mid = n / 2;
    long long answer = 0;
    if (n % 2 == 1) {
        answer = ordered[mid];
    } else {
        answer = (ordered[mid - 1] + ordered[mid]) / 2;
    }
    free(ordered);
    return answer;
}

long long mean_abs_deviation(const long long *values, int n, long long mean) {
    if (n <= 0) {
        return 0;
    }
    long long acc = 0;
    for (int i = 0; i < n; i += 1) {
        if (values[i] > mean) {
            acc += values[i] - mean;
        } else {
            acc += mean - values[i];
        }
    }
    return acc / (long long)n;
}

long long outlier_count(const long long *values, int n) {
    if (n <= 0) {
        return 0;
    }
    long long mean = integer_mean(values, n);
    long long spread = mean_abs_deviation(values, n, mean);
    long long ceiling = mean + spread * 2;
    long long count = 0;
    for (int i = 0; i < n; i += 1) {
        if (values[i] > ceiling) {
            count += 1;
        }
    }
    return count;
}

static int count_buyable(const Store *store, const char *product, const char *retailer) {
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Offer *offer = &store->items[i];
        if (strcmp(offer->product, product) != 0) {
            continue;
        }
        if (!offer_buyable(offer)) {
            continue;
        }
        if (strcmp(offer->retailer, retailer) != 0) {
            continue;
        }
        count += 1;
    }
    return count;
}

void top_retailer(const Store *store, const char *product, char *buf, size_t len) {
    char best[ID_MAX];
    best[0] = '\0';
    int best_count = -1;
    for (int i = 0; i < store->count; i += 1) {
        const Offer *offer = &store->items[i];
        if (strcmp(offer->product, product) != 0) {
            continue;
        }
        if (!offer_buyable(offer)) {
            continue;
        }
        int n = count_buyable(store, product, offer->retailer);
        if (n > best_count) {
            memcpy(best, offer->retailer, strlen(offer->retailer) + 1);
            best_count = n;
        } else if (n == best_count && best[0] != '\0' && strcmp(offer->retailer, best) < 0) {
            memcpy(best, offer->retailer, strlen(offer->retailer) + 1);
        }
    }
    if (best[0] == '\0') {
        snprintf(buf, len, "-");
        return;
    }
    snprintf(buf, len, "%s", best);
}

void print_report(const Store *store, const char *product) {
    int all_count = 0;
    int buyable_count = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Offer *offer = &store->items[i];
        if (strcmp(offer->product, product) != 0) {
            continue;
        }
        all_count += 1;
        if (offer_buyable(offer)) {
            buyable_count += 1;
        }
    }
    long long *values = NULL;
    if (buyable_count > 0) {
        values = (long long *)malloc(sizeof(long long) * (size_t)buyable_count);
    }
    int filled = 0;
    for (int i = 0; i < store->count && values != NULL; i += 1) {
        const Offer *offer = &store->items[i];
        if (strcmp(offer->product, product) != 0) {
            continue;
        }
        if (!offer_buyable(offer)) {
            continue;
        }
        if (filled >= buyable_count) {
            break;
        }
        values[filled] = offer_total(offer);
        filled += 1;
    }
    long long mean = integer_mean(values, filled);
    long long low = 0;
    long long high = 0;
    if (filled > 0) {
        low = values[0];
        high = values[0];
        for (int i = 1; i < filled; i += 1) {
            if (values[i] < low) {
                low = values[i];
            }
            if (values[i] > high) {
                high = values[i];
            }
        }
    }
    char retailer[ID_MAX];
    top_retailer(store, product, retailer, sizeof(retailer));
    printf("COUNT %d\n", all_count);
    printf("BUYABLE %d\n", buyable_count);
    printf("MIN %lld\n", low);
    printf("MAX %lld\n", high);
    printf("MEDIAN %lld\n", integer_median(values, filled));
    printf("MEAN %lld\n", mean);
    printf("OUTLIERS %lld\n", outlier_count(values, filled));
    printf("TOP_RETAILER %s\n", retailer);
    if (values != NULL) {
        free(values);
    }
}

long long savings(long long base_total, long long best_total) {
    if (base_total <= 0) {
        return 0;
    }
    long long delta = base_total - best_total;
    if (delta < 0) {
        return 0;
    }
    return (delta * 10000) / base_total;
}
