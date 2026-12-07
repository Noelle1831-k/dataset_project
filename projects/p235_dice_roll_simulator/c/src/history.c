#include "app.h"

void record_action(State *st, const char *label, const char *detail) {
    if (st->nactions >= MAX_ACTIONS) {
        return;
    }
    st->action_seq += 1;
    Action *item = &st->actions[st->nactions];
    item->seq = st->action_seq;
    snprintf(item->label, sizeof(item->label), "%s", label);
    snprintf(item->detail, sizeof(item->detail), "%s", detail);
    st->nactions += 1;
}

static void shift_history(State *st) {
    int idx = 1;
    while (idx < st->nhistory) {
        st->history[idx - 1] = st->history[idx];
        idx += 1;
    }
    st->nhistory -= 1;
}

void push_snapshot(State *st, const char *label, const char *detail) {
    if (st->nhistory >= MAX_HISTORY) {
        shift_history(st);
    }
    Snapshot *snap = &st->history[st->nhistory];
    snap->nrolls = st->nrolls;
    memcpy(snap->rolls, st->rolls, sizeof(Roll) * (size_t)st->nrolls);
    snap->next_id = st->next_id;
    snap->rng = st->rng;
    snap->action_len = st->nactions;
    snap->action_seq = st->action_seq;
    snprintf(snap->label, sizeof(snap->label), "%s", label);
    snprintf(snap->detail, sizeof(snap->detail), "%s", detail);
    st->nhistory += 1;
}

static void restore_snapshot(State *st, const Snapshot *snap) {
    memcpy(st->rolls, snap->rolls, sizeof(Roll) * (size_t)snap->nrolls);
    st->nrolls = snap->nrolls;
    st->next_id = snap->next_id;
    st->rng = snap->rng;
    st->nactions = snap->action_len;
    st->action_seq = snap->action_seq;
}

void cmd_undo(State *st, char *toks[], int n, char *out, size_t cap) {
    if (!st->ready) {
        out_line(out, cap, "ERR E_STATE");
        return;
    }
    if (n != 1) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    if (st->nhistory == 0) {
        out_line(out, cap, "ERR E_EMPTY");
        return;
    }
    Snapshot *snap = &st->history[st->nhistory - 1];
    char label[MAX_LABEL];
    snprintf(label, sizeof(label), "%s", snap->label);
    st->nhistory -= 1;
    restore_snapshot(st, snap);
    st->undos += 1;
    record_action(st, "UNDO", label);
    out_line(out, cap, "OK UNDO action=%s rolls=%d", label, st->nrolls);
}
