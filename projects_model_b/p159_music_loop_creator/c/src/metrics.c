#include "common.h"

void met_print_filter(Loop *const loops[], int count)
{
    for (int index = 0; index < count; ++index) {
        const Loop *loop = loops[index];
        printf("LOOP %s instrument=%s tempo=%d steps=%d hits=%d "
               "density_bp=%" PRId64 " energy=%" PRId64 "\n",
               loop->id, dom_name(loop->instrument), loop->tempo, loop->steps,
               dom_hits(loop), dom_density(loop), dom_energy(loop));
    }
    printf("TOTAL %d\n", count);
}

void met_detail(const Loop *loop)
{
    int64_t weighted = 0;
    int peak = 0;
    int low = 128;
    int high = -1;
    printf("REPORT %s instrument=%s tempo=%d steps=%d hits=%d "
           "density_bp=%" PRId64 " energy=%" PRId64 "\n",
           loop->id, dom_name(loop->instrument), loop->tempo, loop->steps,
           dom_hits(loop), dom_density(loop), dom_energy(loop));
    for (int step = 0; step < loop->steps; ++step) {
        const int note = loop->notes[step];
        if (note < 0) {
            continue;
        }
        const int vel = loop->vels[step];
        weighted += (int64_t)note * vel;
        if (vel > peak) {
            peak = vel;
        }
        if (note < low) {
            low = note;
        }
        if (note > high) {
            high = note;
        }
        printf("CELL %d note=%d vel=%d\n", step, note, vel);
    }
    const int64_t energy = dom_energy(loop);
    const int64_t mean_note = energy == 0 ? 0 : weighted / energy;
    const int64_t span = high >= 0 ? high - low : 0;
    printf("STATS mean_note=%" PRId64 " peak=%d span=%" PRId64 "\n",
           mean_note, peak, span);
    printf("END %s\n", loop->id);
}

static int int_compare(const void *left, const void *right)
{
    const int first = *(const int *)left;
    const int second = *(const int *)right;
    return (first > second) - (first < second);
}

void met_aggregate(Context *context)
{
    Loop *loops[MAX_LOOPS];
    const int count = reg_all(context, loops, MAX_LOOPS);
    int64_t total_hits = 0;
    int64_t tempo_sum = 0;
    int64_t density_sum = 0;
    int tempos[MAX_LOOPS];
    for (int index = 0; index < count; ++index) {
        total_hits += dom_hits(loops[index]);
        tempo_sum += loops[index]->tempo;
        density_sum += dom_density(loops[index]);
        tempos[index] = loops[index]->tempo;
    }
    const int64_t avg_tempo = count == 0 ? 0 : tempo_sum / count;
    const int64_t avg_density = count == 0 ? 0 : density_sum / count;
    qsort(tempos, (size_t)count, sizeof(tempos[0]), int_compare);
    int64_t median = 0;
    if (count > 0) {
        const int middle = count / 2;
        median = count % 2 == 1
                     ? tempos[middle]
                     : ((int64_t)tempos[middle - 1] + tempos[middle]) / 2;
    }
    const Loop *winner = NULL;
    for (int index = 0; index < count; ++index) {
        if (winner == NULL || dom_energy(loops[index]) > dom_energy(winner)) {
            winner = loops[index];
        }
    }
    printf("REPORT loops=%d hits=%" PRId64 " avg_tempo=%" PRId64
           " median_tempo=%" PRId64 " avg_density_bp=%" PRId64 "\n",
           count, total_hits, avg_tempo, median, avg_density);
    printf("TOP_ENERGY %s %" PRId64 "\n", winner == NULL ? "-" : winner->id,
           winner == NULL ? 0 : dom_energy(winner));
}
