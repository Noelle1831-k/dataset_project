#include "app.h"

void project_record(Project *p)
{
    Snapshot *snap = NULL;
    if (p->hist_count >= MAX_HISTORY) {
        for (int i = 0; i + 1 < p->hist_count; i++) {
            p->hist[i] = p->hist[i + 1];
        }
        p->hist_count = MAX_HISTORY - 1;
    }
    snap = &p->hist[p->hist_count];
    snap->next_idx = p->next_idx;
    snap->cue_count = p->cue_count;
    if (p->cue_count > 0) {
        memcpy(snap->cues, p->cues, sizeof(Cue) * (size_t)p->cue_count);
    }
    p->hist_count++;
}

int project_undo(Project *p)
{
    Snapshot *snap = NULL;
    if (p->hist_count <= 0) {
        return 0;
    }
    p->hist_count--;
    snap = &p->hist[p->hist_count];
    p->next_idx = snap->next_idx;
    p->cue_count = snap->cue_count;
    if (snap->cue_count > 0) {
        memcpy(p->cues, snap->cues, sizeof(Cue) * (size_t)snap->cue_count);
    }
    return 1;
}

void cmd_undo(Store *s, const Tokens *t, Output *o)
{
    if (t->count != 2) {
        out_err(o, "SYNTAX");
        return;
    }
    Project *p = store_get(s, t->items[1]);
    if (p == NULL) {
        out_err(o, "NO_PROJECT");
        return;
    }
    if (!project_undo(p)) {
        out_err(o, "NO_UNDO");
        return;
    }
    out_add(o, "OK UNDO %d", p->hist_count);
}
