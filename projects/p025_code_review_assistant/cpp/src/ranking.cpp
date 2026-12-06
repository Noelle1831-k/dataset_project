#include "app.hpp"

static bool ranking_better(const Entry *a, const Entry *b) {
    if (a->report.millis != b->report.millis) {
        return a->report.millis > b->report.millis;
    }
    return a->id < b->id;
}

void ranking_sort(std::vector<Entry *> &ranked) {
    int i = 1;
    while (i < (int)ranked.size()) {
        Entry *cur = ranked[i];
        int j = i - 1;
        while (j >= 0 && !ranking_better(ranked[j], cur)) {
            ranked[j + 1] = ranked[j];
            j--;
        }
        ranked[j + 1] = cur;
        i++;
    }
}
