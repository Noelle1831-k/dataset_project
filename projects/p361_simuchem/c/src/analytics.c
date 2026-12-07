#include "app.h"

static int compare_ll(const void *a, const void *b) {
    long long va = *(const long long *)a;
    long long vb = *(const long long *)b;
    if (va < vb) {
        return -1;
    }
    if (va > vb) {
        return 1;
    }
    return 0;
}

long long median_of(const long long *values, int n) {
    if (n == 0) {
        return 0;
    }
    long long ordered[MAX_RUNS];
    int i = 0;
    while (i < n) {
        ordered[i] = values[i];
        i += 1;
    }
    qsort(ordered, (size_t)n, sizeof(long long), compare_ll);
    if (n % 2 == 1) {
        return ordered[n / 2];
    }
    return ordered[n / 2 - 1];
}

void collect_stats(Store *st, Stats *stats) {
    stats->count = st->run_count;
    stats->rate_sum = 0;
    stats->abs_delta_sum = 0;
    stats->activation_sum = 0;
    long long rates[MAX_RUNS];
    int i = 0;
    while (i < st->run_count) {
        const RunRecord *rec = &st->runs[i];
        stats->rate_sum += (long long)rec->rate;
        long long delta = (long long)rec->delta_e;
        if (delta < 0) {
            stats->abs_delta_sum += -delta;
        } else {
            stats->abs_delta_sum += delta;
        }
        stats->activation_sum += (long long)rec->activation;
        rates[i] = (long long)rec->rate;
        i += 1;
    }
    if (stats->count > 0) {
        stats->mean_rate = stats->rate_sum / stats->count;
        stats->mean_activation = stats->activation_sum / stats->count;
        stats->max_rate = st->runs[0].rate;
        stats->min_rate = st->runs[0].rate;
        stats->max_activation = st->runs[0].activation;
        stats->min_activation = st->runs[0].activation;
        int k = 1;
        while (k < st->run_count) {
            if (st->runs[k].rate > stats->max_rate) {
                stats->max_rate = st->runs[k].rate;
            }
            if (st->runs[k].rate < stats->min_rate) {
                stats->min_rate = st->runs[k].rate;
            }
            if (st->runs[k].activation > stats->max_activation) {
                stats->max_activation = st->runs[k].activation;
            }
            if (st->runs[k].activation < stats->min_activation) {
                stats->min_activation = st->runs[k].activation;
            }
            k += 1;
        }
        stats->first_id = st->runs[0].run_id;
        stats->last_id = st->runs[st->run_count - 1].run_id;
    } else {
        stats->mean_rate = 0;
        stats->mean_activation = 0;
        stats->max_rate = 0;
        stats->min_rate = 0;
        stats->max_activation = 0;
        stats->min_activation = 0;
        stats->first_id = 0;
        stats->last_id = 0;
    }
    stats->median_rate = median_of(rates, stats->count);
    count_by_verdict(st, &stats->exergic, &stats->endergic, &stats->neutral);
}

void format_stats(const Stats *stats, char *out, int cap) {
    snprintf(out, (size_t)cap,
             "STATS %d\nID %d %d\nSUM %lld %lld %lld\nMEAN %lld %lld\nMEDIAN %lld\n"
             "MAX %d %d\nMIN %d %d\nVERD %d %d %d",
             stats->count, stats->first_id, stats->last_id,
             stats->rate_sum, stats->abs_delta_sum, stats->activation_sum,
             stats->mean_rate, stats->mean_activation, stats->median_rate,
             stats->max_rate, stats->max_activation,
             stats->min_rate, stats->min_activation,
             stats->exergic, stats->endergic, stats->neutral);
}

void format_run(const RunRecord *rec, char *out, int cap) {
    snprintf(out, (size_t)cap, "RUN %d %s %s %d %d %d %d %s",
             rec->run_id, rec->reactant, rec->catalyst,
             rec->delta_e, rec->activation, rec->rate,
             rec->yield_pct, rec->verdict);
}
