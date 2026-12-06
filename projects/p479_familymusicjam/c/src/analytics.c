#include "app.h"

static int compare_ints(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

static int lower_median(int *values, int n) {
    if (n <= 0) {
        return 0;
    }
    qsort(values, (size_t)n, sizeof(int), compare_ints);
    return values[(n - 1) / 2];
}

void compute_stats(const Track *rows, int n, Stats *st) {
    int i = 0;
    int k = 0;
    int unique = 0;
    int *durations = NULL;
    long long tempo_sum = 0;
    int has_tempo = 0;
    st->count = n;
    st->total_duration = 0;
    st->total_score = 0;
    st->mean_tempo = 0;
    st->median_duration = 0;
    st->min_tempo = 0;
    st->max_tempo = 0;
    st->muted = 0;
    st->instruments = 0;
    if (n <= 0) {
        return;
    }
    durations = (int *)malloc((size_t)n * sizeof(int));
    if (durations == NULL) {
        return;
    }
    for (i = 0; i < n; i++) {
        const Track *track = &rows[i];
        st->total_duration += track->duration;
        st->total_score += track_score(track);
        tempo_sum += track->tempo;
        durations[i] = track->duration;
        if (track->muted == 1) {
            st->muted += 1;
        }
        if (!has_tempo) {
            st->min_tempo = track->tempo;
            st->max_tempo = track->tempo;
            has_tempo = 1;
        } else if (track->tempo < st->min_tempo) {
            st->min_tempo = track->tempo;
        } else if (track->tempo > st->max_tempo) {
            st->max_tempo = track->tempo;
        }
    }
    for (i = 0; i < n; i++) {
        int seen = 0;
        for (k = 0; k < i; k++) {
            if (strcmp(rows[k].instrument, rows[i].instrument) == 0) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            unique += 1;
        }
    }
    st->instruments = unique;
    st->median_duration = lower_median(durations, n);
    st->mean_tempo = (int)(tempo_sum / (long long)n);
    free(durations);
}

void cmd_stats(Store *store, char *tokens[], int n) {
    Stats st;
    Track *rows = NULL;
    int count = 0;
    (void)tokens;
    if (n != 1) {
        printf("ERR %s\n", ERR_SYNTAX);
        return;
    }
    count = store_copy_all(store, &rows);
    compute_stats(rows, count, &st);
    printf("STATS count=%d total_duration=%lld mean_tempo=%d median_duration=%d min_tempo=%d max_tempo=%d muted=%d instruments=%d total_score=%lld\n",
           st.count, st.total_duration, st.mean_tempo, st.median_duration,
           st.min_tempo, st.max_tempo, st.muted, st.instruments, st.total_score);
    free(rows);
}
