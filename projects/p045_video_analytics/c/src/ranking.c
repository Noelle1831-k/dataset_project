#include "app.h"

int rank_cmp(const void *left, const void *right) {
    const Video *a = *(Video *const *)left;
    const Video *b = *(Video *const *)right;
    long long objects_a = total_objects(a);
    long long objects_b = total_objects(b);
    if (objects_a != objects_b) {
        return objects_a > objects_b ? -1 : 1;
    }
    int segs_a = segment_count(a);
    int segs_b = segment_count(b);
    if (segs_a != segs_b) {
        return segs_a > segs_b ? -1 : 1;
    }
    if (a->duration != b->duration) {
        return a->duration < b->duration ? -1 : 1;
    }
    return strcmp(a->vid, b->vid);
}

int video_selected(const Video *video, const char *kind) {
    if (strcmp(kind, "ALL") == 0) {
        return 1;
    }
    return strcmp(video->kind, kind) == 0;
}

void handle_rank(Store *st, const Tokens *tokens) {
    const char *kind = NULL;
    long long k = 0;
    Video **picked = NULL;
    int picked_count = 0;
    int i = 0;
    long long emitted = 0;
    if (tokens->count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    kind = parse_kind(tokens->items[1]);
    if (strcmp(tokens->items[1], "ALL") == 0) {
        kind = "ALL";
    }
    if (kind == NULL) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_range(tokens->items[2], 1, 100000, &k)) {
        printf("ERR ARGS\n");
        return;
    }
    if (st->count > 0) {
        picked = (Video **)malloc((size_t)st->count * sizeof(Video *));
        if (picked == NULL) {
            printf("ERR ARGS\n");
            return;
        }
    }
    i = 0;
    while (i < st->count) {
        if (video_selected(st->videos[i], kind)) {
            picked[picked_count] = st->videos[i];
            picked_count += 1;
        }
        i += 1;
    }
    if (picked_count > 1) {
        qsort(picked, (size_t)picked_count, sizeof(Video *), rank_cmp);
    }
    i = 0;
    while (i < picked_count) {
        if (emitted >= k) {
            break;
        }
        Video *video = picked[i];
        printf("RANK %s %lld %d %lld\n", video->vid, total_objects(video),
               segment_count(video), video->duration);
        emitted += 1;
        i += 1;
    }
    printf("END %lld\n", emitted);
    if (picked != NULL) {
        free(picked);
    }
}
