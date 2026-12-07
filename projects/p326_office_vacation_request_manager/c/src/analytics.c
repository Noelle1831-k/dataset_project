#include "app.h"

static const char *busiest_kind(const int *counts) {
    const char *best = "NONE";
    int best_hits = 0;
    int kind = 0;
    while (kind < 3) {
        if (counts[kind] > best_hits) {
            best = kind_name(kind);
            best_hits = counts[kind];
        }
        kind += 1;
    }
    return best;
}

static void sort_days(int *days, int count) {
    int pos = 1;
    while (pos < count) {
        int item = days[pos];
        int scan = pos;
        while (scan > 0 && days[scan - 1] > item) {
            days[scan] = days[scan - 1];
            scan -= 1;
        }
        days[scan] = item;
        pos += 1;
    }
}

void cmd_stats(Store *st, const Tokens *tk) {
    if (tk->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int pending = store_count_status(st, ST_PENDING);
    int approved = store_count_status(st, ST_APPROVED);
    int rejected = store_count_status(st, ST_REJECTED);
    int used = 0;
    int urgent = 0;
    int kind_counts[3] = {0, 0, 0};
    int days[MAX_REQ];
    int ndays = 0;
    int staff = 0;
    int i = 0;
    while (i < st->nreq) {
        Request *row = &st->requests[i];
        int seen = 0;
        int j = 0;
        while (j < i) {
            if (strcmp(st->requests[j].emp, row->emp) == 0) {
                seen = 1;
                break;
            }
            j += 1;
        }
        if (!seen) {
            staff += 1;
        }
        if (row->status == ST_PENDING) {
            if (row->priority >= 7) {
                urgent += 1;
            }
        } else if (row->status == ST_APPROVED) {
            used += row->days;
            days[ndays] = row->days;
            ndays += 1;
            kind_counts[row->kind] += 1;
        }
        i += 1;
    }
    sort_days(days, ndays);
    int avg = 0;
    int median = 0;
    if (approved > 0) {
        avg = used / approved;
        median = days[(ndays - 1) / 2];
    }
    printf("STATS %d %d %d %d %d %d %d %s %d %d\n", st->nreq, pending, approved,
           rejected, used, avg, median, busiest_kind(kind_counts), staff, urgent);
}

void cmd_window(Store *st, const Tokens *tk) {
    if (tk->count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int lo = 0;
    int hi = 0;
    if (!parse_int(tk->tokens[1], 1, 365, &lo) ||
        !parse_int(tk->tokens[2], 1, 365, &hi) || lo > hi) {
        printf("ERR ARG\n");
        return;
    }
    int buckets[367];
    int i = 0;
    while (i < 367) {
        buckets[i] = 0;
        i += 1;
    }
    int hits = 0;
    int covered = 0;
    i = 0;
    while (i < st->nreq) {
        Request *row = &st->requests[i];
        i += 1;
        if (row->status != ST_APPROVED) {
            continue;
        }
        int first = row->start;
        int last = row->start + row->days - 1;
        if (first > hi || last < lo) {
            continue;
        }
        if (first < lo) {
            first = lo;
        }
        if (last > hi) {
            last = hi;
        }
        hits += 1;
        covered += last - first + 1;
        int day = first;
        while (day <= last) {
            buckets[day] += 1;
            day += 1;
        }
    }
    int peak = 0;
    int pos = lo;
    while (pos <= hi) {
        if (buckets[pos] > peak) {
            peak = buckets[pos];
        }
        pos += 1;
    }
    printf("WINDOW %d %d %d %d %d\n", lo, hi, hits, covered, peak);
}
