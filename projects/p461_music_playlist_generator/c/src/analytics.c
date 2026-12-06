#include "app.h"

int median_duration(int *durations, int n) {
    if (n == 0) {
        return 0;
    }
    for (int i = 1; i < n; i += 1) {
        int current = durations[i];
        int probe = i - 1;
        while (probe >= 0 && durations[probe] > current) {
            durations[probe + 1] = durations[probe];
            probe -= 1;
        }
        durations[probe + 1] = current;
    }
    if (n % 2 == 1) {
        return durations[n / 2];
    }
    return (durations[n / 2 - 1] + durations[n / 2]) / 2;
}

const char *top_genre(const Store *st) {
    const char *best = "-";
    int best_count = 0;
    for (int i = 0; i < st->song_n; i += 1) {
        const char *candidate = st->songs[i].genre;
        int count = 0;
        for (int j = 0; j < st->song_n; j += 1) {
            if (strcmp(st->songs[j].genre, candidate) == 0) {
                count += 1;
            }
        }
        if (count > best_count) {
            best_count = count;
            best = candidate;
        } else if (count == best_count && best_count > 0 &&
                   strcmp(candidate, best) < 0) {
            best = candidate;
        }
    }
    return best;
}

void cmd_stats(Store *st, int argc, char **argv) {
    (void)argv;
    if (argc != 1) {
        printf("ERR ARGS\n");
        return;
    }
    int durations[MAX_SONGS];
    long total_energy = 0;
    for (int i = 0; i < st->song_n; i += 1) {
        durations[i] = st->songs[i].dur;
        total_energy += st->songs[i].energy;
    }
    int mean_energy = 0;
    if (st->song_n > 0) {
        mean_energy = (int)(total_energy / st->song_n);
    }
    int median = median_duration(durations, st->song_n);
    const char *genre = top_genre(st);
    printf("STATS songs=%d playlists=%d mean_energy=%d median_dur=%d top_genre=%s\n",
           st->song_n, st->pl_n, mean_energy, median, genre);
}
