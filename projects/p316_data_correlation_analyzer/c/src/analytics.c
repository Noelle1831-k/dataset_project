#include "app.h"

long long isqrt_ll(long long number) {
    if (number <= 0) {
        return 0;
    }
    long long current = number;
    long long nxt = (current + 1) / 2;
    while (nxt < current) {
        current = nxt;
        nxt = (current + number / current) / 2;
    }
    return current;
}

const char *direction(long long rbp) {
    if (rbp > 0) {
        return "pos";
    }
    if (rbp < 0) {
        return "neg";
    }
    return "zero";
}

const char *strength(long long rbp) {
    long long magnitude = rbp < 0 ? -rbp : rbp;
    if (magnitude >= 9000) {
        return "strong";
    }
    if (magnitude >= 7000) {
        return "moderate";
    }
    if (magnitude >= 4000) {
        return "weak";
    }
    return "none";
}

void correlation(const Variable *first, const Variable *second,
                 long long *rbp_out, int *pairs_out) {
    int n = 0;
    long long sx = 0;
    long long sy = 0;
    long long sxy = 0;
    long long sxx = 0;
    long long syy = 0;
    int pos = 0;
    while (pos < first->count) {
        int index = first->samples[pos].index;
        int other = 0;
        bool found = false;
        int scan = 0;
        while (scan < second->count) {
            if (second->samples[scan].index == index) {
                other = second->samples[scan].value;
                found = true;
                break;
            }
            scan += 1;
        }
        if (found) {
            long long x = first->samples[pos].value;
            long long y = other;
            n += 1;
            sx += x;
            sy += y;
            sxy += x * y;
            sxx += x * x;
            syy += y * y;
        }
        pos += 1;
    }
    *pairs_out = n;
    *rbp_out = 0;
    if (n < 2) {
        return;
    }
    long long varx = n * sxx - sx * sx;
    long long vary = n * syy - sy * sy;
    if (varx <= 0 || vary <= 0) {
        return;
    }
    long long cov = n * sxy - sx * sy;
    long long scale = isqrt_ll(varx) * isqrt_ll(vary);
    if (scale == 0) {
        return;
    }
    long long magnitude = (cov < 0 ? -cov : cov) * 10000;
    long long rounded = (2 * magnitude + scale) / (2 * scale);
    if (rounded > 10000) {
        rounded = 10000;
    }
    if (cov < 0) {
        rounded = -rounded;
    }
    *rbp_out = rounded;
}

void command_corr(Store *store, char **args, int argc, Buffer *out) {
    if (argc != 2) {
        buffer_line(out, "ERR SYNTAX");
        return;
    }
    if (!is_name(args[0]) || !is_name(args[1])) {
        buffer_line(out, "ERR NAME");
        return;
    }
    Variable *first = store_lookup(store, args[0]);
    Variable *second = store_lookup(store, args[1]);
    if (first == NULL || second == NULL) {
        buffer_line(out, "ERR NOENT");
        return;
    }
    long long rbp = 0;
    int pairs = 0;
    correlation(first, second, &rbp, &pairs);
    if (pairs < 3) {
        buffer_line(out, "ERR FEW");
        return;
    }
    buffer_format(out, "CORR %s %s %lld %d %s %s", first->name, second->name,
                  rbp, pairs, direction(rbp), strength(rbp));
    buffer_line(out, "");
}

void command_stats(Store *store, char **args, int argc, Buffer *out) {
    (void)args;
    if (argc != 0) {
        buffer_line(out, "ERR SYNTAX");
        return;
    }
    int total = 0;
    Variable *ordered = store_ordered(store, &total);
    long long pairs = 0;
    long long best_abs = -1;
    bool has_best = false;
    char best_tag[40];
    best_tag[0] = '\0';
    long long best_rbp = 0;
    int i = 0;
    while (i < total) {
        int j = i + 1;
        while (j < total) {
            long long rbp = 0;
            int count = 0;
            correlation(&ordered[i], &ordered[j], &rbp, &count);
            pairs += count;
            if (count >= 3) {
                long long score = rbp < 0 ? -rbp : rbp;
                char tag[40];
                snprintf(tag, sizeof(tag), "%s:%s", ordered[i].name,
                         ordered[j].name);
                bool better = score > best_abs;
                if (!better && score == best_abs && has_best) {
                    better = strcmp(tag, best_tag) < 0;
                }
                if (better) {
                    best_abs = score;
                    has_best = true;
                    strcpy(best_tag, tag);
                    best_rbp = rbp;
                }
            }
            j += 1;
        }
        i += 1;
    }
    buffer_format(out, "STATS vars=%d samples=%d pairs=%lld", store->count,
                  store_total_samples(store), pairs);
    if (has_best) {
        buffer_format(out, " best=%s:%lld", best_tag, best_rbp);
    } else {
        buffer_text(out, " best=none");
    }
    buffer_line(out, "");
    if (ordered != NULL) {
        free(ordered);
    }
}

void command_matrix(Store *store, char **args, int argc, Buffer *out) {
    (void)args;
    if (argc != 0) {
        buffer_line(out, "ERR SYNTAX");
        return;
    }
    int total = 0;
    Variable *ordered = store_ordered(store, &total);
    buffer_format(out, "MATRIX %d", total);
    buffer_line(out, "");
    int row = 0;
    while (row < total) {
        buffer_text(out, "MAT ");
        buffer_text(out, ordered[row].name);
        int col = 0;
        while (col < total) {
            long long rbp = 0;
            int count = 0;
            correlation(&ordered[row], &ordered[col], &rbp, &count);
            long long cell = rbp;
            if (strcmp(ordered[row].name, ordered[col].name) == 0 &&
                count >= 3) {
                cell = 10000;
            }
            buffer_format(out, " %lld", cell);
            col += 1;
        }
        buffer_text(out, "\n");
        row += 1;
    }
    if (ordered != NULL) {
        free(ordered);
    }
}
