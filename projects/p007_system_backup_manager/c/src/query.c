#include "app.h"

void command_list(Vault *vault, TokenList *tokens, Out *out) {
    if (tokens->count != 3) {
        out_add(out, "%s", ERR_ARGS);
        return;
    }
    Volume *vol = vault_find(vault, tokens->items[1]);
    if (vol == NULL) {
        out_add(out, "%s", ERR_NOTFOUND);
        return;
    }
    long long limit = 0;
    int cap = 0;
    if (!valid_int(tokens->items[2], &limit) || !clamp_limit(limit, &cap)) {
        out_add(out, "%s", ERR_RANGE);
        return;
    }
    long long logical = 0;
    long long stored = 0;
    volume_totals(vol, &logical, &stored);
    out_add(out, "LIST %s n=%d total=%lld stored=%lld",
            tokens->items[1], vol->snap_count, logical, stored);
    Snapshot shown[MAX_LIMIT];
    int taken = select_recent(vol, cap, shown, MAX_LIMIT);
    for (int i = 0; i < taken; i += 1) {
        char label[16];
        snapshot_label(&shown[i], label, sizeof(label));
        out_add(out, "  S%d kind=%s label=%s stored=%lld saving=%lld",
                shown[i].sid, shown[i].kind, label, shown[i].stored,
                snapshot_savings(&shown[i]));
    }
    if (taken < vol->snap_count) {
        out_add(out, "  ... %d more", vol->snap_count - taken);
    }
}

void command_restore(Vault *vault, TokenList *tokens, Out *out) {
    if (tokens->count != 3) {
        out_add(out, "%s", ERR_ARGS);
        return;
    }
    Volume *vol = vault_find(vault, tokens->items[1]);
    if (vol == NULL) {
        out_add(out, "%s", ERR_NOTFOUND);
        return;
    }
    long long value = 0;
    if (!valid_int(tokens->items[2], &value)) {
        out_add(out, "%s", ERR_SNAP);
        return;
    }
    if (value < 1 || value > (long long)vol->snap_count) {
        out_add(out, "%s", ERR_SNAP);
        return;
    }
    int sid = (int)value;
    const Snapshot *snap = &vol->snaps[sid - 1];
    long long cost = restore_cost(vol->snaps, vol->snap_count, sid);
    long long ck = checksum(cost, snap->logical);
    int ok = 0;
    if (snap->stored > 0 || strcmp(snap->kind, "full") == 0) {
        ok = 1;
    }
    out_add(out, "RESTORE %s S%d cost=%lld kind=%s ok=%d ck=%lld",
            tokens->items[1], sid, cost, snap->kind, ok, ck);
}
