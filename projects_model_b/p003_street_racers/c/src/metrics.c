#include "common.h"

static int cmp_int_asc(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

void met_stats(const Registry *registry, const LexedLine *line,
               char *out, size_t cap) {
    static const char *allowed[] = {"class"};
    static const char *classes[] = {"all", "stock", "muscle", "tuner"};
    if (lex_extra(line, allowed, 1)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    const char *klass = "all";
    if (lex_arg(line, "class") != NULL) {
        int index = lex_choice(lex_arg(line, "class"), classes, 4);
        if (index < 0) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        klass = classes[index];
    }
    int racers = 0;
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(klass, "all") == 0 || strcmp(registry->racers[i].klass, klass) == 0) {
            racers += 1;
        }
    }
    int scores[SR_MAX_RESULTS];
    int runs = 0;
    int busts = 0;
    int best = 0;
    int64_t sum = 0;
    for (int i = 0; i < registry->result_count; ++i) {
        const RaceResult *item = &registry->results[i];
        if (strcmp(klass, "all") != 0 && strcmp(item->klass, klass) != 0) {
            continue;
        }
        scores[runs] = item->score;
        runs += 1;
        sum += item->score;
        if (item->score > best) {
            best = item->score;
        }
        busts += item->busted;
    }
    int mean = 0;
    int median = 0;
    int p90 = 0;
    if (runs > 0) {
        mean = (int)(sum / runs);
        qsort(scores, (size_t)runs, sizeof(int), cmp_int_asc);
        int middle = runs / 2;
        if (runs % 2 == 1) {
            median = scores[middle];
        } else {
            median = (scores[middle - 1] + scores[middle]) / 2;
        }
        p90 = scores[((runs - 1) * 90) / 100];
    }
    snprintf(out, cap,
             "OK STATS racers=%d runs=%d mean=%d median=%d p90=%d best=%d busts=%d",
             racers, runs, mean, median, p90, best, busts);
}
