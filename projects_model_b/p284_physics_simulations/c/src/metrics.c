#include "common.h"

static int cmp_i64(const void *left, const void *right) {
    i64 a = *(const i64 *)left;
    i64 b = *(const i64 *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

void met_evaluate(const Registry *reg, i64 steps, i64 time, Stats *out) {
    i64 energies[MAX_BODIES];
    Totals totals;
    reg_aggregate(reg, &totals);
    out->bodies = (i64)reg->count;
    out->steps = steps;
    out->time = time;
    out->mass = totals.mass;
    out->momentum = totals.momentum;
    out->energy = totals.energy;
    for (int i = 0; i < reg->count; i++) dom_energy(&reg->items[i], &energies[i]);
    qsort(energies, (size_t)reg->count, sizeof(i64), cmp_i64);
    out->mean = reg->count == 0 ? 0 : totals.energy / (i64)reg->count;
    out->median = 0;
    out->p90 = 0;
    out->outliers = 0;
    if (reg->count > 0) {
        int middle = reg->count / 2;
        out->median = reg->count % 2 == 1 ? energies[middle]
                                         : (energies[middle - 1] + energies[middle]) / 2;
        int rank = (int)((9 * (i64)reg->count + 9) / 10);
        out->p90 = energies[rank - 1];
    }
    for (int i = 0; i < reg->count; i++) {
        if (energies[i] > 2 * out->mean) out->outliers++;
    }
}

void met_body_line(const char *label, const Body *body, char *out, size_t cap) {
    i64 energy = 0;
    dom_energy(body, &energy);
    snprintf(out, cap,
             "%s id=%s mass=%" PRId64 " x=%" PRId64 " v=%" PRId64 " q=%" PRId64 " ke=%" PRId64,
             label, body->ident, body->mass, body->x, body->v, body->q, energy);
}

void met_report_line(const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT bodies=%" PRId64 " steps=%" PRId64 " time=%" PRId64
             " mass=%" PRId64 " momentum=%" PRId64 " energy=%" PRId64
             " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " outliers=%" PRId64,
             stats->bodies, stats->steps, stats->time, stats->mass, stats->momentum,
             stats->energy, stats->mean, stats->median, stats->p90, stats->outliers);
}
