#include "app.h"

static const long long TIME_MAX = 1000000000LL;

typedef struct {
    long long index;
    long long start;
    long long end;
    long long text;
} CueView;

static int view_compare(const void *left_ptr, const void *right_ptr) {
    const CueView *left = (const CueView *)left_ptr;
    const CueView *right = (const CueView *)right_ptr;
    if (left->start != right->start) {
        return left->start < right->start ? -1 : 1;
    }
    if (left->end != right->end) {
        return left->end < right->end ? -1 : 1;
    }
    if (left->index != right->index) {
        return left->index < right->index ? -1 : 1;
    }
    return 0;
}

static bool view_overlaps(const CueView *view, long long from_ms, long long to_ms) {
    if (view->start > to_ms) {
        return false;
    }
    if (view->end < from_ms) {
        return false;
    }
    return true;
}

void cmd_query(Store *store, TokenList *args) {
    if (args->count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    char tid[ID_LEN];
    long long from_ms = 0;
    long long to_ms = 0;
    if (!parse_ident(args->items[0], tid)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_bounded(args->items[1], 0, TIME_MAX, &from_ms)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_bounded(args->items[2], 0, TIME_MAX, &to_ms)) {
        printf("ERR ARGS\n");
        return;
    }
    if (from_ms > to_ms) {
        printf("ERR RANGE\n");
        return;
    }
    Track *track = store_find(store, tid);
    if (track == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    int count = track->cue_count;
    CueView *views = (CueView *)malloc(sizeof(CueView) * (size_t)(count > 0 ? count : 1));
    if (views == NULL) {
        printf("ERR CAP\n");
        return;
    }
    int picked = 0;
    for (int i = 0; i < count; i += 1) {
        CueView view;
        view.index = (long long)i;
        view.start = effective_start(track, &track->cues[i]);
        view.end = effective_end(track, &track->cues[i]);
        view.text = track->cues[i].text;
        if (view_overlaps(&view, from_ms, to_ms)) {
            views[picked] = view;
            picked += 1;
        }
    }
    qsort(views, (size_t)picked, sizeof(CueView), view_compare);
    printf("QUERY %d\n", picked);
    for (int i = 0; i < picked; i += 1) {
        printf("CUE %lld %lld %lld %lld\n", views[i].index, views[i].start, views[i].end, views[i].text);
    }
    printf("END\n");
    free(views);
}
