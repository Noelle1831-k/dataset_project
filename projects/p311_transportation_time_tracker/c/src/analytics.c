#include "app.h"

static int speed_of(const char *mode) {
    if (strcmp(mode, "walk") == 0) {
        return 80;
    }
    if (strcmp(mode, "bike") == 0) {
        return 250;
    }
    if (strcmp(mode, "drive") == 0) {
        return 600;
    }
    return 400;
}

static int delay_bp_of(const char *mode) {
    if (strcmp(mode, "walk") == 0) {
        return 0;
    }
    if (strcmp(mode, "bike") == 0) {
        return 25;
    }
    if (strcmp(mode, "drive") == 0) {
        return 60;
    }
    return 45;
}

static int wait_base_of(const char *mode) {
    if (strcmp(mode, "drive") == 0) {
        return 1;
    }
    if (strcmp(mode, "transit") == 0) {
        return 5;
    }
    return 0;
}

int analytics_estimate(const char *mode, int dist, int start, int traffic) {
    int speed = speed_of(mode);
    int base = (dist + speed - 1) / speed;
    int delaybp = traffic * delay_bp_of(mode);
    int travel = (base * (10000 + delaybp) + 9999) / 10000;
    int wait = wait_base_of(mode);
    if (strcmp(mode, "transit") == 0) {
        wait = 5 + start % 6;
    }
    return travel + wait;
}

bool analytics_has_delay(const Record *rec) {
    return rec->actual >= 0;
}

int analytics_delay(const Record *rec) {
    return rec->actual - rec->dur;
}

static int compare_int(const void *left, const void *right) {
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

void analytics_format_stats(const Record *records, int n, char *out, int cap) {
    int total = 0;
    int on_time = 0;
    int delayed = 0;
    for (int i = 0; i < n; i += 1) {
        total += records[i].dur;
        if (!analytics_has_delay(&records[i])) {
            continue;
        }
        if (analytics_delay(&records[i]) <= 5) {
            on_time += 1;
        } else {
            delayed += 1;
        }
    }
    if (n == 0) {
        snprintf(out, (size_t)cap, "STATS 0 0 0 0 0 0 0");
        return;
    }
    int durs[MAX_RECORDS];
    for (int i = 0; i < n; i += 1) {
        durs[i] = records[i].dur;
    }
    qsort(durs, (size_t)n, sizeof(int), compare_int);
    int mean = total / n;
    int median = durs[(n - 1) / 2];
    int maxv = durs[n - 1];
    snprintf(out, (size_t)cap, "STATS %d %d %d %d %d %d %d",
             n, total, mean, median, maxv, on_time, delayed);
}
