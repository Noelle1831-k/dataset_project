#include "common.h"

static int score_compare(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

static int64_t median_value(const int64_t *ordered, size_t count) {
    if (count == 0) {
        return 0;
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

void met_summarize(const NoteList *list, Summary *summary) {
    summary->count = list->count;
    summary->avg = 0;
    summary->median = 0;
    summary->p90 = 0;
    if (list->count == 0) {
        return;
    }
    int64_t *scores = (int64_t *)malloc(list->count * sizeof(int64_t));
    if (scores == NULL) {
        return;
    }
    int64_t total = 0;
    for (size_t index = 0; index < list->count; ++index) {
        scores[index] = list->items[index]->score;
        total += scores[index];
    }
    qsort(scores, list->count, sizeof(int64_t), score_compare);
    summary->avg = total / (int64_t)list->count;
    summary->median = median_value(scores, list->count);
    size_t p90_index = ((list->count - 1) * 90) / 100;
    summary->p90 = scores[p90_index];
    free(scores);
}

void met_render(const NoteList *list, size_t limit) {
    Summary summary;
    met_summarize(list, &summary);
    printf("STATS count=%zu avg=%" PRId64 " median=%" PRId64 " p90=%" PRId64 "\n",
           summary.count, summary.avg, summary.median, summary.p90);
    NoteList top;
    srch_top(list, limit, &top);
    for (size_t index = 0; index < top.count; ++index) {
        Note *note = top.items[index];
        printf("TOP %s %" PRId64 " %s\n", note->id, note->score, note->tag);
    }
    srch_list_free(&top);
}
