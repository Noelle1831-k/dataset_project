#include "app.h"

static int ranking_worse(const Entry *left, const Entry *right) {
    if (left->report.score != right->report.score) {
        return left->report.score < right->report.score;
    }
    return left->id > right->id;
}

void ranking_sort(Entry *ranked, int total) {
    for (int i = 1; i < total; i++) {
        Entry cur = ranked[i];
        int j = i - 1;
        while (j >= 0) {
            if (!ranking_worse(&ranked[j], &cur)) {
                break;
            }
            ranked[j + 1] = ranked[j];
            j--;
        }
        ranked[j + 1] = cur;
    }
}
