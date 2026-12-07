#include "app.h"

Header analytics_header(Row *rows, int n, long long total) {
    Header h;
    h.total = total;
    h.categories = n;
    h.over = 0;
    int i = 0;
    while (i < n) {
        if (rows[i].spend > rows[i].budget) {
            h.over++;
        }
        i++;
    }
    h.avg = 0;
    if (n > 0) {
        h.avg = total / (long long)n;
    }
    return h;
}

long long analytics_basis_points(long long part, long long whole) {
    if (whole <= 0) {
        return 0;
    }
    if (part <= 0) {
        return 0;
    }
    return (part * 10000LL) / whole;
}

const char *analytics_advice(long long spend, long long budget) {
    if (budget <= 0) {
        if (spend > 0) {
            return "OVER";
        }
        return "OK";
    }
    if (spend > budget) {
        return "OVER";
    }
    if (spend * 10LL >= budget * 9LL) {
        return "NEAR";
    }
    return "OK";
}

void analytics_format_header(const Header *h, char *out, size_t cap) {
    snprintf(out, cap, "REPORT %lld %d %d %lld", h->total, h->categories,
             h->over, h->avg);
}

void analytics_format_cat(const Row *row, long long total, char *out, size_t cap) {
    long long pct = analytics_basis_points(row->spend, total);
    snprintf(out, cap, "CAT %s %lld %lld %lld %lld", row->name, row->spend,
             row->budget, row->delta, pct);
}

int analytics_under_count(Row *rows, int n) {
    int count = 0;
    int i = 0;
    while (i < n) {
        if (rows[i].delta > 0) {
            count++;
        }
        i++;
    }
    return count;
}
