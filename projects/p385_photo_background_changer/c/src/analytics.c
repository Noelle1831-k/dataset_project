#include "app.h"

static void sort_values(int *values, int n) {
    for (int i = 1; i < n; i += 1) {
        int hold = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > hold) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = hold;
    }
}

int median_of(const int *values, int n) {
    if (n <= 0) {
        return 0;
    }
    int ordered[MAX_CANVASES];
    for (int i = 0; i < n; i += 1) {
        ordered[i] = values[i];
    }
    sort_values(ordered, n);
    int mid = n / 2;
    if (n % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

void stats_print(const State *st) {
    int count = st->count;
    int total_pixels = 0;
    int total_subject = 0;
    int applied = 0;
    int scores[MAX_CANVASES];
    int used = 0;
    for (int i = 0; i < count; i += 1) {
        const Canvas *canvas = &st->canvases[i];
        total_pixels += canvas_area(canvas);
        total_subject += canvas->subject;
        scores[used] = coverage_bp(canvas);
        used += 1;
        if (canvas->applied != 0) {
            applied += 1;
        }
    }
    int mean_bp = 0;
    if (count > 0) {
        mean_bp = total_subject * 10000 / total_pixels;
    }
    int max_bp = 0;
    for (int i = 0; i < used; i += 1) {
        if (scores[i] > max_bp) {
            max_bp = scores[i];
        }
    }
    printf("OK %d %d %d %d %d %d %d\n", count, total_pixels, total_subject,
           mean_bp, median_of(scores, used), max_bp, applied);
}
