#include "app.h"

static int compare_code(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void compute_stats(const FileEntry *entries, int count, Summary *out) {
    int codes[MAX_FILES];
    int index = 0;
    memset(out, 0, sizeof(Summary));
    out->files = count;
    for (index = 0; index < count; index += 1) {
        int code = code_lines(&entries[index]);
        codes[index] = code;
        out->loc += entries[index].loc;
        out->code += code;
        out->blank += entries[index].blank;
        out->comment += entries[index].comment;
        out->cplx += entries[index].cplx;
    }
    if (count == 0) {
        return;
    }
    out->mean = out->code / count;
    qsort(codes, (size_t)count, sizeof(int), compare_code);
    out->median = codes[(count - 1) / 2];
    out->maximum = codes[count - 1];
    for (index = 0; index < count; index += 1) {
        if (codes[index] > out->mean) {
            out->outliers += 1;
        }
    }
}

void format_stats(const Summary *summary, char *buffer, size_t cap) {
    snprintf(buffer, cap,
             "OK STATS files=%d loc=%d code=%d blank=%d comment=%d cplx=%d "
             "mean=%d median=%d max=%d outliers=%d",
             summary->files, summary->loc, summary->code, summary->blank,
             summary->comment, summary->cplx, summary->mean, summary->median,
             summary->maximum, summary->outliers);
}
