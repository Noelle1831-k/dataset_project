#include "app.h"

void cmd_init(State *st, char *toks[], int n, char *out, size_t cap) {
    if (n != 4) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    int dice = 0;
    int sides = 0;
    int seed = 0;
    if (!parse_int(toks[1], &dice) || !parse_int(toks[2], &sides) ||
        !parse_int(toks[3], &seed)) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    if (dice < 1 || dice > 8 || sides < 2 || sides > 100) {
        out_line(out, cap, "ERR E_RANGE");
        return;
    }
    if (seed < 0 || seed > 2147483646) {
        out_line(out, cap, "ERR E_RANGE");
        return;
    }
    state_reset(st, dice, sides, seed);
    char detail[MAX_DETAIL];
    snprintf(detail, sizeof(detail), "dice=%d sides=%d", dice, sides);
    record_action(st, "INIT", detail);
    out_line(out, cap, "OK INIT dice=%d sides=%d seed=%d", dice, sides, seed);
}

void cmd_roll(State *st, char *toks[], int n, char *out, size_t cap) {
    if (!st->ready) {
        out_line(out, cap, "ERR E_STATE");
        return;
    }
    if (n != 2) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    int count = 0;
    if (!parse_int(toks[1], &count)) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    if (count < 1 || count > 50) {
        out_line(out, cap, "ERR E_RANGE");
        return;
    }
    if (st->nrolls + count > MAX_ROLLS) {
        out_line(out, cap, "ERR E_FULL");
        return;
    }
    char detail[MAX_DETAIL];
    snprintf(detail, sizeof(detail), "count=%d", count);
    push_snapshot(st, "ROLL", detail);
    int batch_sum = 0;
    for (int k = 0; k < count; k += 1) {
        Roll *rec = &st->rolls[st->nrolls];
        rec->id = st->next_id;
        rec->ndice = st->dice;
        rec->total = 0;
        for (int d = 0; d < st->dice; d += 1) {
            int face = next_value(st);
            rec->dice[d] = face;
            rec->total += face;
        }
        score_roll(rec->dice, rec->ndice, rec->total, st->sides,
                   &rec->score, rec->kind);
        char body[MAX_DICE * 4];
        format_faces(rec->dice, rec->ndice, body, sizeof(body));
        st->nrolls += 1;
        st->next_id += 1;
        batch_sum += rec->total;
        out_line(out, cap, "ROLL %d %s TOTAL=%d SCORE=%d KIND=%s",
                 rec->id, body, rec->total, rec->score, rec->kind);
    }
    record_action(st, "ROLL", detail);
    out_line(out, cap, "OK ROLL n=%d sum=%d", count, batch_sum);
}

void cmd_drop(State *st, char *toks[], int n, char *out, size_t cap) {
    if (!st->ready) {
        out_line(out, cap, "ERR E_STATE");
        return;
    }
    if (n != 2) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    int rid = 0;
    if (!parse_int(toks[1], &rid)) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    if (rid < 1) {
        out_line(out, cap, "ERR E_RANGE");
        return;
    }
    int idx = find_roll(st, rid);
    if (idx < 0) {
        out_line(out, cap, "ERR E_NOTFOUND");
        return;
    }
    char detail[MAX_DETAIL];
    snprintf(detail, sizeof(detail), "id=%d", rid);
    push_snapshot(st, "DROP", detail);
    for (int i = idx; i + 1 < st->nrolls; i += 1) {
        st->rolls[i] = st->rolls[i + 1];
    }
    st->nrolls -= 1;
    record_action(st, "DROP", detail);
    out_line(out, cap, "OK DROP %d", rid);
}
