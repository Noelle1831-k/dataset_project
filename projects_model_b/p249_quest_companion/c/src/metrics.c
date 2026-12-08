#include "common.h"

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    return left < right ? -1 : left > right ? 1 : 0;
}

StatusCode met_compute(const Quest *quests, size_t count, MetStats *out, ErrCode *err) {
    int64_t *values;
    int64_t total = 0;
    size_t index;
    memset(out, 0, sizeof(*out));
    out->count = count;
    values = (int64_t *)malloc((count == 0 ? 1 : count) * sizeof(int64_t));
    if (values == NULL) {
        return fail_with(err, "CMD");
    }
    for (index = 0; index < count; ++index) {
        int64_t progress = dom_progress(&quests[index]);
        int64_t score = dom_score(&quests[index]);
        total += progress;
        values[index] = progress;
        if (score > out->top_score) {
            out->top_score = score;
        }
        if (strcmp(quests[index].status, "ACTIVE") == 0) {
            out->active += 1;
        } else if (strcmp(quests[index].status, "PAUSED") == 0) {
            out->paused += 1;
        } else if (strcmp(quests[index].status, "COMPLETE") == 0) {
            out->complete += 1;
        }
    }
    qsort(values, count, sizeof(int64_t), compare_i64);
    if (count > 0) {
        out->mean = total / (int64_t)count;
        out->median = values[(count - 1) / 2];
        out->p90 = values[((count - 1) * 90) / 100];
    }
    free(values);
    return ST_OK;
}

void met_render_stats(const MetStats *stats, Line *out) {
    snprintf(out->text, sizeof(out->text),
             "STATS count=%zu active=%zu paused=%zu complete=%zu mean_progress=%" PRId64
             " median_progress=%" PRId64 " p90_progress=%" PRId64 " top_score=%" PRId64,
             stats->count, stats->active, stats->paused, stats->complete,
             stats->mean, stats->median, stats->p90, stats->top_score);
}

void met_render_quest(const Quest *quest, size_t history, Line *out) {
    char tags[64];
    dom_tag_text(quest, tags);
    snprintf(out->text, sizeof(out->text),
             "QUEST id=%s name=%s category=%s difficulty=%" PRId64 " objectives=%" PRId64
             " tags=%s done=%" PRId64 " status=%s progress=%" PRId64
             " score=%" PRId64 " history=%zu",
             quest->id, quest->name, quest->category, quest->difficulty, quest->objectives,
             tags, quest->done, quest->status, dom_progress(quest), dom_score(quest), history);
}

void met_render_register(const Quest *quest, size_t history, Line *out) {
    char tags[64];
    dom_tag_text(quest, tags);
    snprintf(out->text, sizeof(out->text),
             "OK REGISTER id=%s name=%s category=%s difficulty=%" PRId64
             " objectives=%" PRId64 " tags=%s done=%" PRId64 " status=%s progress=%" PRId64
             " score=%" PRId64 " history=%zu",
             quest->id, quest->name, quest->category, quest->difficulty, quest->objectives,
             tags, quest->done, quest->status, dom_progress(quest), dom_score(quest), history);
}

void met_render_update(const Quest *quest, size_t history, Line *out) {
    snprintf(out->text, sizeof(out->text),
             "OK UPDATE id=%s done=%" PRId64 " status=%s progress=%" PRId64
             " score=%" PRId64 " history=%zu",
             quest->id, quest->done, quest->status, dom_progress(quest),
             dom_score(quest), history);
}

void met_render_rollback(const Quest *quest, int64_t steps, size_t history, Line *out) {
    snprintf(out->text, sizeof(out->text),
             "OK ROLLBACK id=%s steps=%" PRId64 " done=%" PRId64 " status=%s progress=%" PRId64
             " score=%" PRId64 " history=%zu",
             quest->id, steps, quest->done, quest->status, dom_progress(quest),
             dom_score(quest), history);
}

void met_render_match(const Quest *quest, Line *out) {
    snprintf(out->text, sizeof(out->text),
             "MATCH id=%s progress=%" PRId64 " status=%s category=%s score=%" PRId64,
             quest->id, dom_progress(quest), quest->status, quest->category,
             dom_score(quest));
}

void met_render_rank(size_t rank, const Quest *quest, const char *metric, Line *out) {
    snprintf(out->text, sizeof(out->text),
             "RANK rank=%zu id=%s value=%" PRId64,
             rank, quest->id, srch_metric_value(quest, metric));
}
