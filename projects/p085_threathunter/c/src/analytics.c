#include "app.h"

static int compare_scores(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int compare_names(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}

static int compare_ts_order(const void *left, const void *right) {
    const Event *a = (const Event *)left;
    const Event *b = (const Event *)right;
    if (a->ts != b->ts) {
        return (a->ts < b->ts) ? -1 : 1;
    }
    if (a->eid < b->eid) {
        return -1;
    }
    if (a->eid > b->eid) {
        return 1;
    }
    return 0;
}

static int compare_host_order(const void *left, const void *right) {
    const Event *a = (const Event *)left;
    const Event *b = (const Event *)right;
    int host_order = strcmp(a->host, b->host);
    if (host_order != 0) {
        return host_order;
    }
    return compare_ts_order(left, right);
}

static int compare_hits(const void *left, const void *right) {
    const HuntHit *a = (const HuntHit *)left;
    const HuntHit *b = (const HuntHit *)right;
    if (a->best != b->best) {
        return (a->best > b->best) ? -1 : 1;
    }
    return strcmp(a->host, b->host);
}

void score_summary(const Event *events, int count, Summary *summary) {
    summary->count = count;
    if (count == 0) {
        summary->total = 0;
        summary->avg = 0;
        summary->median = 0;
        summary->maxv = 0;
        summary->minv = 0;
        return;
    }
    static int scores[MAX_EVENTS];
    int total = 0;
    int highest = SCORE_MIN;
    int lowest = SCORE_MAX;
    int i = 0;
    while (i < count) {
        int score = events[i].score;
        total += score;
        if (score > highest) {
            highest = score;
        }
        if (score < lowest) {
            lowest = score;
        }
        scores[i] = score;
        i += 1;
    }
    qsort(scores, (size_t)count, sizeof(int), compare_scores);
    int middle = count / 2;
    if (count % 2 == 1) {
        summary->median = scores[middle];
    } else {
        summary->median = (scores[middle - 1] + scores[middle]) / 2;
    }
    summary->total = total;
    summary->avg = total / count;
    summary->maxv = highest;
    summary->minv = lowest;
}

void cmd_stats(Store *store, const TokenList *args) {
    if (args->count != 0) {
        printf("ERR E_CMD\n");
        return;
    }
    static Event events[MAX_EVENTS];
    int count = collect_values(store, events);
    Summary summary;
    score_summary(events, count, &summary);
    char names[CATEGORY_COUNT][CAT_MAX + 1];
    int i = 0;
    while (i < CATEGORY_COUNT) {
        memcpy(names[i], CATEGORY_NAMES[i], strlen(CATEGORY_NAMES[i]) + 1);
        i += 1;
    }
    qsort(names, CATEGORY_COUNT, CAT_MAX + 1, compare_names);
    int used = 0;
    i = 0;
    while (i < CATEGORY_COUNT) {
        int n = 0;
        int j = 0;
        while (j < count) {
            if (strcmp(events[j].cat, names[i]) == 0) {
                n += 1;
            }
            j += 1;
        }
        if (n > 0) {
            used += 1;
        }
        i += 1;
    }
    printf("OK %d %d %d %d %d %d %d\n", summary.count, summary.total,
           summary.avg, summary.median, summary.maxv, summary.minv, used);
    i = 0;
    while (i < CATEGORY_COUNT) {
        int n = 0;
        int subtotal = 0;
        int j = 0;
        while (j < count) {
            if (strcmp(events[j].cat, names[i]) == 0) {
                n += 1;
                subtotal += events[j].score;
            }
            j += 1;
        }
        if (n > 0) {
            printf("%s %d %d\n", names[i], n, subtotal);
        }
        i += 1;
    }
}

HuntCell widest_window(Event *events, int count, int window) {
    HuntCell cell;
    cell.best = 0;
    cell.start = 0;
    if (count == 0) {
        return cell;
    }
    qsort(events, (size_t)count, sizeof(Event), compare_ts_order);
    int left = 0;
    int right = 0;
    while (right < count) {
        while (events[right].ts - events[left].ts > window) {
            left += 1;
        }
        int span = right - left + 1;
        if (span > cell.best) {
            cell.best = span;
            cell.start = events[left].ts;
        }
        right += 1;
    }
    return cell;
}

void cmd_hunt(Store *store, const TokenList *args) {
    if (args->count != 2) {
        printf("ERR E_CMD\n");
        return;
    }
    int window = 0;
    if (!parse_integer(args->items[0], 1, WINDOW_MAX, &window)) {
        printf("ERR E_RANGE\n");
        return;
    }
    int mincount = 0;
    if (!parse_integer(args->items[1], 2, MINCOUNT_MAX, &mincount)) {
        printf("ERR E_RANGE\n");
        return;
    }
    static Event events[MAX_EVENTS];
    static Event scratch[MAX_EVENTS];
    static HuntHit hits[MAX_EVENTS];
    int count = collect_values(store, events);
    if (count > 1) {
        qsort(events, (size_t)count, sizeof(Event), compare_host_order);
    }
    int hit_count = 0;
    int i = 0;
    while (i < count) {
        int j = i + 1;
        while (j < count && strcmp(events[i].host, events[j].host) == 0) {
            j += 1;
        }
        int width = j - i;
        int pos = 0;
        while (pos < width) {
            scratch[pos] = events[i + pos];
            pos += 1;
        }
        HuntCell cell = widest_window(scratch, width, window);
        if (cell.best >= mincount) {
            hits[hit_count].best = cell.best;
            hits[hit_count].start = cell.start;
            memcpy(hits[hit_count].host, events[i].host, HOST_MAX + 1);
            hit_count += 1;
        }
        i = j;
    }
    if (hit_count > 1) {
        qsort(hits, (size_t)hit_count, sizeof(HuntHit), compare_hits);
    }
    printf("OK %d\n", hit_count);
    i = 0;
    while (i < hit_count) {
        printf("%s %d %d\n", hits[i].host, hits[i].best, hits[i].start);
        i += 1;
    }
}
