#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static int64_t owner_count(const Note *notes, size_t count) {
    int64_t owners = 0;
    for (size_t index = 0; index < count; ++index) {
        bool seen = false;
        for (size_t prior = 0; prior < index; ++prior) {
            if (strcmp(notes[prior].owner, notes[index].owner) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            owners += 1;
        }
    }
    return owners;
}

Summary met_summary(const Note *notes, size_t count, int64_t deleted) {
    Summary summary;
    int64_t *values = NULL;
    int64_t total = 0;
    memset(&summary, 0, sizeof(summary));
    summary.active = (int64_t)count;
    summary.deleted = deleted;
    summary.owners = owner_count(notes, count);
    if (count > 0) {
        values = (int64_t *)malloc(count * sizeof(int64_t));
    }
    if (values != NULL) {
        for (size_t index = 0; index < count; ++index) {
            values[index] = notes[index].words;
            total += notes[index].words;
        }
        qsort(values, count, sizeof(int64_t), compare_values);
        summary.median = values[(count - 1) / 2];
        summary.p90 = values[(9 * count + 9) / 10 - 1];
    }
    summary.total_words = total;
    summary.mean = count == 0 ? 0 : total / (int64_t)count;
    free(values);
    return summary;
}

void met_format_stats(const Note *notes, size_t count, int64_t deleted,
                      char *out, size_t cap) {
    Summary summary = met_summary(notes, count, deleted);
    snprintf(out, cap, "STATS active=%" PRId64 " deleted=%" PRId64
             " owners=%" PRId64 " total_words=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64, summary.active,
             summary.deleted, summary.owners, summary.total_words,
             summary.mean, summary.median, summary.p90);
}

void met_format_note(const Note *note, char *out, size_t cap) {
    char collaborators[512];
    if (dom_collaborators_text(note, collaborators, sizeof(collaborators)) !=
        ERR_NONE) {
        snprintf(collaborators, sizeof(collaborators), "-");
    }
    snprintf(out, cap, "NOTE id=%s owner=%s tag=%s words=%" PRId64
             " version=%" PRId64 " collaborators=%s status=%s", note->id,
             note->owner, note->tag, note->words, note->version,
             collaborators, note->active ? "active" : "deleted");
}

void met_format_history(const Revision *revision, char *out, size_t cap) {
    snprintf(out, cap, "HISTORY version=%" PRId64 " words=%" PRId64
             " tag=%s owner=%s actor=%s action=%s", revision->version,
             revision->words, revision->tag, revision->owner,
             revision->actor, revision->action);
}

void met_format_filter(size_t count, char *out, size_t cap) {
    snprintf(out, cap, "FILTER count=%zu", count);
}

void met_format_rank(const OwnerRow *row, size_t rank, char *out, size_t cap) {
    snprintf(out, cap, "RANK rank=%zu owner=%s notes=%" PRId64
             " words=%" PRId64, rank, row->owner, row->notes, row->words);
}
