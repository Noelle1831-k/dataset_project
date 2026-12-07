#include "common.h"

int srch_filter(const DomScale *scale, int low, int high, int *out, int max) {
    int count = 0;
    for (int i = 0; i < scale->count && count < max; i++) {
        int pitch = scale->pitches[i].pitch;
        if (pitch >= low && pitch <= high) {
            out[count] = pitch;
            count++;
        }
    }
    return count;
}

void srch_format(const int *pitches, int count, char *out, size_t cap) {
    size_t used = 0;
    if (cap == 0) {
        return;
    }
    out[0] = '\0';
    for (int i = 0; i < count; i++) {
        char piece[24];
        snprintf(piece, sizeof(piece), "%d", pitches[i]);
        size_t need = strlen(piece) + (i == 0 ? 0 : 1);
        if (used + need >= cap) {
            break;
        }
        if (i != 0) {
            out[used] = ',';
            used++;
            out[used] = '\0';
        }
        strcpy(out + used, piece);
        used += strlen(piece);
    }
}

static int compare_scales(const void *left, const void *right) {
    const DomScale *a = *(const DomScale *const *)left;
    const DomScale *b = *(const DomScale *const *)right;
    if (a->count != b->count) {
        return b->count - a->count;
    }
    int span_a = dom_scale_span(a);
    int span_b = dom_scale_span(b);
    if (span_a != span_b) {
        return span_b - span_a;
    }
    if (a->root != b->root) {
        return a->root - b->root;
    }
    return strcmp(a->id, b->id);
}

static void append_text(char *out, size_t cap, size_t *used, const char *text) {
    size_t length = strlen(text);
    if (*used + length >= cap) {
        length = cap - *used - 1;
    }
    memcpy(out + *used, text, length);
    *used += length;
    out[*used] = '\0';
}

void srch_leaderboard(DomScale **scales, int count, int limit, char *out, size_t cap) {
    int shown = count < limit ? count : limit;
    qsort(scales, (size_t)count, sizeof(DomScale *), compare_scales);
    char header[80];
    snprintf(header, sizeof(header), "LEADERBOARD total=%d shown=%d", count, shown);
    size_t used = 0;
    out[0] = '\0';
    append_text(out, cap, &used, header);
    append_text(out, cap, &used, "\n");
    for (int i = 0; i < shown; i++) {
        char line[160];
        snprintf(line, sizeof(line), "RANK %d id=%s count=%d span=%d root=%d\n",
                 i + 1, scales[i]->id, scales[i]->count,
                 dom_scale_span(scales[i]), scales[i]->root);
        append_text(out, cap, &used, line);
    }
}
