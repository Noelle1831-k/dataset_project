#include "app.h"

void build_stats(const Store *store, char *out, size_t cap) {
    int count = store->note_count;
    int marked = 0;
    int maximum = 0;
    long long total = 0;
    for (int i = 0; i < count; ++i) {
        total += store->notes[i].score;
        marked += store->notes[i].marked;
        if (store->notes[i].score > maximum) {
            maximum = store->notes[i].score;
        }
    }
    long long average = 0;
    if (count > 0) {
        average = total / count;
    }
    snprintf(out, cap, "STATS notes=%d books=%d marked=%d avg=%lld max=%d",
             count, store->book_count, marked, average, maximum);
}
