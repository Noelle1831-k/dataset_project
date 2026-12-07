#include "app.h"

bool stats_line(Store *st, Reject *err) {
    (void)err;
    long long total = st->count;
    long long sum_size = 0;
    long long sum_dur = 0;
    long long oldest = 0;
    long long newest = 0;
    long long durs[MAX_ITEMS];
    int n = 0;
    for (int i = 0; i < st->count; i++) {
        Media *rec = &st->items[i];
        sum_size += rec->size;
        sum_dur += rec->dur;
        durs[n] = rec->dur;
        n += 1;
        if (oldest == 0 || rec->date < oldest) {
            oldest = rec->date;
        }
        if (rec->date > newest) {
            newest = rec->date;
        }
    }
    for (int i = 1; i < n; i++) {
        long long pick = durs[i];
        int j = i - 1;
        while (j >= 0 && durs[j] > pick) {
            durs[j + 1] = durs[j];
            j -= 1;
        }
        durs[j + 1] = pick;
    }
    long long mean = 0;
    long long median = 0;
    if (total > 0) {
        mean = sum_size / total;
        median = durs[(total - 1) / 2];
    }
    printf("OK STATS %lld %lld %lld %lld %lld %d %d %d %lld %lld\n", total, sum_size, sum_dur,
           mean, median, kind_count(st, "IMG"), kind_count(st, "VID"), kind_count(st, "AUD"),
           oldest, newest);
    return true;
}
