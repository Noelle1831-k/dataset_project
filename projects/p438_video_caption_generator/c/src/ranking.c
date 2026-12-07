/* Caption wrapping, confidence scoring and deterministic TOP-K ranking. */

#include "app.h"

long long char_budget(long long ms) {
    return (ms * CHARS_PER_SEC) / 1000;
}

int wrap_words(const char *text, long long budget, char lines[][TEXT_MAX + 1],
               int max_lines) {
    long long width = budget > 0 ? budget : 1;
    char work[TEXT_MAX + 1];
    char current[TEXT_MAX + 1];
    strcpy(work, text);
    current[0] = '\0';
    int count = 0;
    char *pos = work;
    while (*pos != '\0') {
        while (*pos == ' ') {
            pos += 1;
        }
        if (*pos == '\0') {
            break;
        }
        char *begin = pos;
        while (*pos != '\0' && *pos != ' ') {
            pos += 1;
        }
        int length = (int)(pos - begin);
        char word[TEXT_MAX + 1];
        memcpy(word, begin, (size_t)length);
        word[length] = '\0';
        if (current[0] == '\0') {
            strcpy(current, word);
            continue;
        }
        long long needed = (long long)strlen(current) + 1 + length;
        if (needed <= width) {
            strcat(current, " ");
            strcat(current, word);
        } else {
            if (count < max_lines) {
                strcpy(lines[count], current);
                count += 1;
            }
            strcpy(current, word);
        }
    }
    if (current[0] != '\0' && count < max_lines) {
        strcpy(lines[count], current);
        count += 1;
    }
    return count;
}

long long segment_confidence(long long base, long long chars, long long budget) {
    long long fit = FIT_FULL;
    if (chars > budget) {
        fit = (budget * FIT_FULL) / chars;
    }
    return (base * fit) / FIT_FULL;
}

void build_captions(const Video *video, long long *score, long long *lines) {
    long long conf_sum = 0;
    long long line_total = 0;
    char wrapped[MAX_WRAP][TEXT_MAX + 1];
    for (int i = 0; i < video->seg_count; i += 1) {
        const Segment *seg = &video->segs[i];
        long long span = seg->end - seg->start;
        long long budget = char_budget(span);
        long long chars = (long long)strlen(seg->text);
        conf_sum += segment_confidence(video->base, chars, budget);
        int count = wrap_words(seg->text, budget, wrapped, MAX_WRAP);
        line_total += count;
    }
    *lines = line_total;
    if (video->seg_count > 0) {
        *score = conf_sum / video->seg_count;
    } else {
        *score = 0;
    }
}

static int cmp_rank(const void *pa, const void *pb) {
    const Video *a = *(const Video *const *)pa;
    const Video *b = *(const Video *const *)pb;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->lines != b->lines) {
        return a->lines > b->lines ? -1 : 1;
    }
    return strcmp(a->vid, b->vid);
}

int handle_top(Store *store, char args[][MAX_TOKEN], int nargs) {
    if (nargs != 1) {
        printf("ERR ARG\n");
        return 0;
    }
    long long k = 0;
    if (!parse_int(args[0], &k)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (k < 1 || k > TOP_LIMIT) {
        printf("ERR ARG\n");
        return 0;
    }
    const Video *pool[MAX_VIDEOS];
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (store->videos[i].generated) {
            pool[count] = &store->videos[i];
            count += 1;
        }
    }
    qsort(pool, (size_t)count, sizeof(pool[0]), cmp_rank);
    int limit = (int)k;
    if (limit > count) {
        limit = count;
    }
    printf("OK TOP %d\n", limit);
    for (int pos = 0; pos < limit; pos += 1) {
        printf("RANK %d %s %lld %lld\n", pos + 1, pool[pos]->vid,
               pool[pos]->score, pool[pos]->lines);
    }
    return 1;
}
