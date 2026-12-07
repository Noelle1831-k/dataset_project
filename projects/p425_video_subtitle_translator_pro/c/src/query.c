#include "app.h"

void print_cue(const Cue *cue) {
    printf("%d %d %d %s %s\n", cue->index, cue->start, cue->end, status_name(cue->status),
           cue->status == STATUS_RAW ? cue->text : cue->trans);
}

static int intersects(const Cue *cue, int low, int high) {
    if (cue->start > high) {
        return 0;
    }
    if (cue->end < low) {
        return 0;
    }
    return 1;
}

void do_query(AppState *state, char **args, int nargs) {
    if (nargs != 3) {
        printf("ERR ARGC\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    Video *video = lookup_video(state, args[0]);
    if (video == NULL) {
        printf("ERR NO_VIDEO\n");
        return;
    }
    long long low = 0;
    long long high = 0;
    if (!parse_int(args[1], &low) || !parse_int(args[2], &high)) {
        printf("ERR NUM\n");
        return;
    }
    if (low < 0 || high < 0 || low > high) {
        printf("ERR RANGE\n");
        return;
    }
    Cue *rows[MAX_CUES];
    int count = sort_cues(video, rows);
    Cue *hits[MAX_CUES];
    int hit_count = 0;
    for (int i = 0; i < count; i += 1) {
        if (intersects(rows[i], (int)low, (int)high)) {
            hits[hit_count] = rows[i];
            hit_count += 1;
        }
    }
    printf("QUERY %s %d\n", video->vid, hit_count);
    for (int i = 0; i < hit_count; i += 1) {
        print_cue(hits[i]);
    }
}
