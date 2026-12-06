#include "app.h"

int mean_severity(const int *values, int n) {
    long long total = 0;
    int i = 0;
    if (n <= 0) {
        return 0;
    }
    while (i < n) {
        total += values[i];
        i += 1;
    }
    return (int)((total * BASIS) / n);
}

int median_severity(int *values, int n) {
    int sorted[MAX_ENTRIES];
    int i = 0;
    if (n <= 0) {
        return 0;
    }
    while (i < n) {
        sorted[i] = values[i];
        i += 1;
    }
    i = 1;
    while (i < n) {
        int key = sorted[i];
        int j = i - 1;
        while (j >= 0 && sorted[j] > key) {
            sorted[j + 1] = sorted[j];
            j -= 1;
        }
        sorted[j + 1] = key;
        i += 1;
    }
    if (n % 2 == 1) {
        return sorted[n / 2];
    }
    return (sorted[n / 2 - 1] + sorted[n / 2]) / 2;
}

static int total_for(App *app, const char *name) {
    int total = 0;
    int i = 0;
    while (i < app->count) {
        if (strcmp(app->records[i].symptom, name) == 0) {
            total += app->records[i].severity;
        }
        i += 1;
    }
    return total;
}

void peak_symptom(App *app, char *out, int width) {
    int best_total = -1;
    int i = 0;
    snprintf(out, width, "%s", "-");
    while (i < app->count) {
        const char *name = app->records[i].symptom;
        int total = total_for(app, name);
        int better = 0;
        if (total > best_total) {
            better = 1;
        } else if (total == best_total && strcmp(name, out) < 0) {
            better = 1;
        }
        if (better) {
            best_total = total;
            snprintf(out, width, "%s", name);
        }
        i += 1;
    }
}

void handle_stats(App *app) {
    int severities[MAX_ENTRIES];
    long long duration = 0;
    char peak[SYMPTOM_MAX];
    int i = 0;
    while (i < app->count) {
        severities[i] = app->records[i].severity;
        duration += app->records[i].duration;
        i += 1;
    }
    peak_symptom(app, peak, SYMPTOM_MAX);
    printf("S count=%d symptoms=%d total=%lld mean=%d median=%d peak=%s\n",
           app->count, count_symptoms(app), duration,
           mean_severity(severities, app->count),
           median_severity(severities, app->count), peak);
    printf("END 1\n");
}

static void sort_trend(Entry *rows, int count) {
    int i = 1;
    while (i < count) {
        Entry key = rows[i];
        int j = i - 1;
        while (j >= 0 && (rows[j].day > key.day ||
               (rows[j].day == key.day && rows[j].id > key.id))) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
        i += 1;
    }
}

void handle_trend(App *app, char *tok[]) {
    const char *selector = tok[1];
    int window = 0;
    int picks[MAX_ENTRIES];
    Entry rows[MAX_ENTRIES];
    int found = 0;
    int width = 0;
    int start = 0;
    int best_start = 0;
    long long running = 0;
    long long best_sum = 0;
    long long mean = 0;
    if (!is_selector(selector)) {
        printf("ERR BAD_SYMPTOM\n");
        return;
    }
    if (!parse_range(tok[2], 1, 20, &window)) {
        printf("ERR BAD_WINDOW\n");
        return;
    }
    found = query_matches(app, selector, picks);
    if (found == 0) {
        printf("T %s 0 -1 0\n", selector);
        printf("END 1\n");
        return;
    }
    for (int i = 0; i < found; i += 1) {
        rows[i] = app->records[picks[i]];
    }
    sort_trend(rows, found);
    width = window;
    if (width > found) {
        width = found;
    }
    for (int i = 0; i < width; i += 1) {
        running += rows[i].severity;
    }
    best_sum = running;
    while (start + width < found) {
        running -= rows[start].severity;
        running += rows[start + width].severity;
        start += 1;
        if (running > best_sum) {
            best_sum = running;
            best_start = start;
        }
    }
    mean = (best_sum * BASIS) / width;
    printf("T %s %d %d %lld\n", selector, found, rows[best_start].day, mean);
    printf("END 1\n");
}
