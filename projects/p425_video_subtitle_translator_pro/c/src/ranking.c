#include "app.h"

int cue_chars(const Cue *cue) {
    const char *text = cue->status == STATUS_RAW ? cue->text : cue->trans;
    return (int)strlen(text);
}

int cue_risk(const Cue *cue) {
    int chars = cue_chars(cue);
    int budget = (cue->end - cue->start) * 20 / 1000;
    int over = chars - budget;
    int risk = over > 0 ? over : 0;
    if (cue->status == STATUS_RAW) {
        risk += 5;
    }
    return risk;
}

void do_rank(AppState *state, char **args, int nargs) {
    if (nargs != 2) {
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
    long long k = 0;
    if (!parse_int(args[1], &k)) {
        printf("ERR NUM\n");
        return;
    }
    if (k <= 0 || k > 256) {
        printf("ERR RANGE\n");
        return;
    }
    Cue *rows[MAX_CUES];
    int count = sort_cues(video, rows);
    int risks[MAX_CUES];
    for (int i = 0; i < count; i += 1) {
        risks[i] = cue_risk(rows[i]);
    }
    int order[MAX_CUES];
    for (int i = 0; i < count; i += 1) {
        order[i] = i;
    }
    for (int i = 1; i < count; i += 1) {
        int key = order[i];
        int j = i - 1;
        while (j >= 0) {
            int a = order[j];
            int b = key;
            int after = 0;
            if (risks[a] != risks[b]) {
                after = risks[a] < risks[b];
            } else if (rows[a]->start != rows[b]->start) {
                after = rows[a]->start > rows[b]->start;
            } else {
                after = rows[a]->index > rows[b]->index;
            }
            if (!after) {
                break;
            }
            order[j + 1] = a;
            j -= 1;
        }
        order[j + 1] = key;
    }
    int keep = (int)k;
    if (keep > count) {
        keep = count;
    }
    printf("RANK %s %d\n", video->vid, keep);
    for (int pos = 0; pos < keep; pos += 1) {
        Cue *cue = rows[order[pos]];
        printf("%d %d %d %d %d %d\n", pos + 1, cue->index, risks[order[pos]], cue_chars(cue),
               cue->start, cue->end);
    }
}
