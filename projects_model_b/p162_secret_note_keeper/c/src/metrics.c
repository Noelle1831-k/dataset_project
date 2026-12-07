#include "common.h"

static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

StatusCode met_summary(const NoteVec *notes, Summary *out)
{
    if (notes->count == 0) {
        return ST_EMPTY;
    }
    int *values = malloc(notes->count * sizeof(int));
    if (values == NULL) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < notes->count; ++i) {
        values[i] = notes->items[i].priority;
    }
    qsort(values, notes->count, sizeof(int), compare_ints);
    int64_t total = 0;
    for (size_t i = 0; i < notes->count; ++i) {
        total += values[i];
    }
    int median;
    if (notes->count % 2 == 1) {
        median = values[notes->count / 2];
    } else {
        size_t middle = notes->count / 2;
        median = (values[middle - 1] + values[middle]) / 2;
    }
    out->count = notes->count;
    out->mean = total / (int64_t)notes->count;
    out->median = median;
    out->low = values[0];
    out->high = values[notes->count - 1];
    out->spread = out->high - out->low;
    free(values);
    return ST_OK;
}

void met_format_stats(const NoteVec *notes, char *out, size_t cap)
{
    if (notes->count == 0) {
        snprintf(out, cap, "STATS count=0 avg=0 median=0 min=0 max=0 spread=0");
        return;
    }
    Summary stats;
    if (met_summary(notes, &stats) != ST_OK) {
        snprintf(out, cap, "STATS count=0 avg=0 median=0 min=0 max=0 spread=0");
        return;
    }
    snprintf(out, cap,
             "STATS count=%zu avg=%" PRId64 " median=%d min=%d max=%d spread=%d",
             stats.count, stats.mean, stats.median, stats.low, stats.high,
             stats.spread);
}

void met_format_note(const Note *note, char *out, size_t cap)
{
    char rendered[MAX_BODY_LEN + 1];
    dom_cipher_body(note->body, rendered, sizeof(rendered));
    int64_t checksum = dom_cipher_checksum(note->body);
    snprintf(out, cap,
             "NOTE id=%" PRId64 " notebook=%s title=%s priority=%d rev=%d "
             "body=%s checksum=%" PRId64,
             note->id, note->notebook, note->title, note->priority, note->rev,
             rendered, checksum);
}

void met_format_list_note(const Note *note, char *out, size_t cap)
{
    snprintf(out, cap,
             "NOTE id=%" PRId64 " notebook=%s title=%s priority=%d rev=%d",
             note->id, note->notebook, note->title, note->priority, note->rev);
}

void met_print_report(const NoteVec *all, const NoteVec *shown, FILE *stream)
{
    char line[LINE_CAP];
    met_format_stats(all, line, sizeof(line));
    fprintf(stream, "%s\n", line);
    if (all->count == 0) {
        fprintf(stream, "NONE count=0\n");
        return;
    }
    for (size_t i = 0; i < shown->count; ++i) {
        const Note *note = &shown->items[i];
        fprintf(stream,
                "RANK rank=%zu id=%" PRId64 " priority=%d title=%s\n",
                i + 1, note->id, note->priority, note->title);
    }
}
