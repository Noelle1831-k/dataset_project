#include "common.h"

static int compare_scores(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

void met_summarize(const Registry *registry, MetricsSummary *summary) {
    memset(summary, 0, sizeof(*summary));
    summary->files = registry->count;
    int64_t *scores = NULL;
    if (registry->count > 0) {
        scores = malloc((size_t)registry->count * sizeof(int64_t));
        if (scores == NULL) {
            return;
        }
    }
    for (int64_t index = 0; index < registry->count; index++) {
        const FileRecord *record = &registry->items[index];
        if (strcmp(record->status, "CLEAN") == 0) {
            summary->clean++;
        } else if (strcmp(record->status, "REVIEW") == 0) {
            summary->review++;
        } else if (strcmp(record->status, "BLOCK") == 0) {
            summary->block++;
        } else {
            summary->pending++;
        }
        if (record->audits > 0) {
            scores[summary->audited++] = record->score;
        }
    }
    if (summary->audited > 0) {
        qsort(scores, (size_t)summary->audited, sizeof(int64_t), compare_scores);
        int64_t total = 0;
        for (int64_t index = 0; index < summary->audited; index++) {
            total += scores[index];
        }
        summary->avg = total / summary->audited;
        int64_t middle = summary->audited / 2;
        if (summary->audited % 2 == 1) {
            summary->median = scores[middle];
        } else {
            summary->median = (scores[middle - 1] + scores[middle]) / 2;
        }
        summary->min = scores[0];
        summary->max = scores[summary->audited - 1];
    }
    free(scores);
}

void met_report(const Registry *registry, int token_count,
                char tokens[][MAX_TOKEN], FILE *out) {
    if (token_count > 2) {
        fprintf(out, "ERR ARG_COUNT\n");
        return;
    }
    if (token_count == 1) {
        MetricsSummary summary;
        met_summarize(registry, &summary);
        fprintf(out, "OK REPORT files=%" PRId64 " audited=%" PRId64
               " clean=%" PRId64 " review=%" PRId64 " block=%" PRId64
               " pending=%" PRId64 " avg=%" PRId64 " median=%" PRId64
               " min=%" PRId64 " max=%" PRId64 "\n",
               summary.files, summary.audited, summary.clean, summary.review,
               summary.block, summary.pending, summary.avg, summary.median,
               summary.min, summary.max);
        return;
    }
    DecodedText id = lex_decode_id(tokens[1]);
    if (id.error != NULL) {
        fprintf(out, "ERR %s\n", id.error);
        return;
    }
    int64_t index = reg_find(registry, id.value);
    if (index < 0) {
        fprintf(out, "ERR NOT_FOUND\n");
        return;
    }
    const FileRecord *record = &registry->items[index];
    fprintf(out, "FILE id=%s path=%s lang=%s lines=%" PRId64 " score=%" PRId64
           " grade=%s status=%s audits=%" PRId64 "\n",
           record->file_id, record->path, record->lang, record->lines,
           record->score, record->grade, record->status, record->audits);
    fprintf(out, "VARS indent=%" PRId64 " naming=%" PRId64 " unused=%" PRId64
           " docs=%" PRId64 "\n",
           record->indent, record->naming, record->unused, record->docs);
}
