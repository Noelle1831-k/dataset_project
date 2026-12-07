#include "common.h"

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    int index = 0;
    if (count <= 0) {
        return 0;
    }
    for (; index < count; ++index) {
        total += values[index];
    }
    return total / (int64_t)count;
}

void met_summary(Registry *reg, Summary *out) {
    int64_t skills[MAX_ROWS];
    int64_t scores[MAX_ROWS];
    int index = 0;
    int best = 0;

    memset(out, 0, sizeof(*out));
    out->total = (int64_t)reg->count;
    reg_status_counts(reg, &out->ready, &out->deployed, &out->kia);
    reg_totals(reg, &out->shots, &out->hits, &out->score);
    for (; index < reg->count; ++index) {
        skills[index] = reg->rows[index].skill;
        scores[index] = reg->rows[index].score;
    }
    out->mean_skill = met_mean(skills, reg->count);
    out->median_score = srch_lower_median(scores, reg->count);
    out->spread = srch_spread(scores, reg->count);
    best = reg_best(reg);
    if (best < 0) {
        snprintf(out->best, sizeof(out->best), "NONE");
    } else {
        snprintf(out->best, sizeof(out->best), "%s", reg->rows[best].oid);
    }
}

void met_render_stats(const Summary *summary, char *buffer, size_t cap) {
    snprintf(buffer, cap,
             "OK STATS total=%" PRId64 " ready=%" PRId64
             " deployed=%" PRId64 " kia=%" PRId64 " shots=%" PRId64
             " hits=%" PRId64 " score=%" PRId64 " mean_skill=%" PRId64
             " median_score=%" PRId64 " spread=%" PRId64 " best=%s",
             summary->total, summary->ready, summary->deployed,
             summary->kia, summary->shots, summary->hits, summary->score,
             summary->mean_skill, summary->median_score, summary->spread,
             summary->best);
}

void met_render_query(const Operative *row, char *buffer, size_t cap) {
    snprintf(buffer, cap,
             "OK QUERY %s rifle=%s status=%s shots=%" PRId64
             " hits=%" PRId64 " score=%" PRId64,
             row->oid, row->rifle, dom_op_name(row->status), row->shots,
             row->hits, row->score);
}

void met_render_engage(const Operative *row, int64_t hit, int64_t points,
                       char *buffer, size_t cap) {
    snprintf(buffer, cap,
             "OK ENGAGE %s hit=%" PRId64 " points=%" PRId64
             " total=%" PRId64,
             row->oid, hit, points, row->score);
}

void met_render_row(const Operative *row, char *buffer, size_t cap) {
    snprintf(buffer, cap, "ROW %s %s %" PRId64 " %" PRId64, row->oid,
             dom_op_name(row->status), row->skill, row->score);
}

void met_render_history(const Entry *entry, char *buffer, size_t cap) {
    snprintf(buffer, cap, "HIST %" PRId64 " %s %s", entry->seq,
             entry->command, entry->arg);
}

int64_t met_ratio(int64_t hits, int64_t shots) {
    if (shots <= 0) {
        return 0;
    }
    return (hits * 10000) / shots;
}
