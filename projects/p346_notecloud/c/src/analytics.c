#include "app.h"

typedef struct {
    char tag[MAX_ID_LEN + 1];
    int count;
} TagCount;

void dominant_tag(Note **notes, int count, char *best, int *best_count) {
    static TagCount counts[MAX_NOTES * MAX_TAGS];
    int used = 0;
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < notes[i]->tag_count; j++) {
            int found = -1;
            for (int k = 0; k < used; k++) {
                if (strcmp(counts[k].tag, notes[i]->tags[j]) == 0) {
                    found = k;
                    break;
                }
            }
            if (found < 0) {
                found = used;
                copy_str(counts[found].tag, MAX_ID_LEN + 1, notes[i]->tags[j]);
                counts[found].count = 0;
                used += 1;
            }
            counts[found].count += 1;
        }
    }
    copy_str(best, MAX_ID_LEN + 1, "-");
    *best_count = 0;
    for (int k = 0; k < used; k++) {
        if (counts[k].count > *best_count
                || (counts[k].count == *best_count && strcmp(counts[k].tag, best) < 0)) {
            copy_str(best, MAX_ID_LEN + 1, counts[k].tag);
            *best_count = counts[k].count;
        }
    }
}

static int compare_ints(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    return (a > b) - (a < b);
}

int score_median(int *scores, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(scores, (size_t)count, sizeof(int), compare_ints);
    return scores[(count - 1) / 2];
}

void cmd_stats(Store *st, char **args, int argc, Out *out) {
    if (argc != 0) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    Note *live[MAX_NOTES];
    int scores[MAX_NOTES];
    int count = store_alive_notes(st, live, MAX_NOTES);
    int total_bytes = 0;
    int tag_total = 0;
    for (int i = 0; i < count; i++) {
        total_bytes += live[i]->body_len;
        tag_total += live[i]->tag_count;
        scores[i] = live[i]->score;
    }
    int mean = count > 0 ? total_bytes / count : 0;
    int median = score_median(scores, count);
    char best[MAX_ID_LEN + 1];
    int best_count = 0;
    dominant_tag(live, count, best, &best_count);
    char one[MAX_TAGS][MAX_ID_LEN + 1];
    char top[MAX_ID_LEN + 1];
    copy_str(one[0], MAX_ID_LEN + 1, best);
    tag_text(one, 1, top, MAX_ID_LEN + 1);
    out_add(out, "STATS nb=%d notes=%d bytes=%d mean=%d median=%d tags=%d top=%s topn=%d rev=%d",
            st->nb_count, count, total_bytes, mean, median, tag_total, top,
            best_count, st->rev);
}
