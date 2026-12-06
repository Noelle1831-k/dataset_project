#include "app.h"

Snapshot capture_snapshot(Volume *vol, const char *kind, long long items,
                          bool explicit_capture) {
    int ratio = volume_ratio(vol);
    long long logical = items;
    long long stored = stored_bytes(logical, ratio);
    int parent = vol->snap_count - 1;
    int sid = vol->snap_count + 1;
    const char *origin = explicit_capture ? "SNAP" : "BACKUP";
    Snapshot snap;
    snapshot_init(&snap, sid, kind, items, logical, stored, parent, origin);
    volume_push(vol, &snap);
    return snap;
}

void command_create(Vault *vault, History *history, TokenList *tokens, Out *out) {
    if (tokens->count != 4) {
        out_add(out, "%s", ERR_ARGS);
        return;
    }
    const char *name = tokens->items[1];
    if (!valid_name(name)) {
        out_add(out, "%s", ERR_RANGE);
        return;
    }
    long long size = 0;
    if (!valid_int(tokens->items[2], &size) || !in_size_range(size)) {
        out_add(out, "%s", ERR_RANGE);
        return;
    }
    long long comp = 0;
    if (!valid_int(tokens->items[3], &comp) || (comp != 0 && comp != 1)) {
        out_add(out, "%s", ERR_RANGE);
        return;
    }
    if (vault_find_name(vault, name) != NULL) {
        out_add(out, "%s", ERR_DUP);
        return;
    }
    char vid[16];
    vault_alloc_vid(vault, vid, sizeof(vid));
    Volume vol;
    volume_init(&vol, vid, name, size, (int)comp);
    if (!vault_add(vault, &vol)) {
        out_add(out, "%s", ERR_RANGE);
        return;
    }
    HistoryEntry entry;
    snprintf(entry.op, sizeof(entry.op), "CREATE");
    snprintf(entry.vid, sizeof(entry.vid), "%s", vid);
    entry.sid = 0;
    entry.items = 0;
    history_push(history, &entry);
    long long gain = compression_gain(size, volume_ratio(&vol));
    out_add(out, "CREATE %s name=%s size=%lld comp=%lld gain=%lld",
            vid, name, size, comp, gain);
}

void command_backup(Vault *vault, History *history, TokenList *tokens, Out *out) {
    if (tokens->count != 3) {
        out_add(out, "%s", ERR_ARGS);
        return;
    }
    Volume *vol = vault_find(vault, tokens->items[1]);
    if (vol == NULL) {
        out_add(out, "%s", ERR_NOTFOUND);
        return;
    }
    long long items = 0;
    if (!valid_int(tokens->items[2], &items) || items > MAX_ITEMS) {
        out_add(out, "%s", ERR_RANGE);
        return;
    }
    const char *kind = vol->snap_count == 0 ? "full" : "incr";
    Snapshot snap = capture_snapshot(vol, kind, items, false);
    HistoryEntry entry;
    snprintf(entry.op, sizeof(entry.op), "BACKUP");
    snprintf(entry.vid, sizeof(entry.vid), "%s", tokens->items[1]);
    entry.sid = snap.sid;
    entry.items = items;
    history_push(history, &entry);
    out_add(out, "BACKUP %s S%d kind=%s stored=%lld saving=%lld",
            tokens->items[1], snap.sid, kind, snap.stored,
            snapshot_savings(&snap));
}

void command_snap(Vault *vault, History *history, TokenList *tokens, Out *out) {
    if (tokens->count != 4) {
        out_add(out, "%s", ERR_ARGS);
        return;
    }
    Volume *vol = vault_find(vault, tokens->items[1]);
    if (vol == NULL) {
        out_add(out, "%s", ERR_NOTFOUND);
        return;
    }
    char kind[8];
    snprintf(kind, sizeof(kind), "%s", tokens->items[2]);
    for (int i = 0; kind[i] != '\0'; i += 1) {
        if (kind[i] >= 'A' && kind[i] <= 'Z') {
            kind[i] = kind[i] + 32;
        }
    }
    if (strcmp(kind, "full") != 0 && strcmp(kind, "incr") != 0) {
        out_add(out, "%s", ERR_KIND);
        return;
    }
    long long items = 0;
    if (!valid_int(tokens->items[3], &items) || items > MAX_ITEMS) {
        out_add(out, "%s", ERR_RANGE);
        return;
    }
    if (strcmp(kind, "incr") == 0 && !volume_has_full(vol)) {
        out_add(out, "%s", ERR_STATE);
        return;
    }
    Snapshot snap = capture_snapshot(vol, kind, items, true);
    HistoryEntry entry;
    snprintf(entry.op, sizeof(entry.op), "SNAP");
    snprintf(entry.vid, sizeof(entry.vid), "%s", tokens->items[1]);
    entry.sid = snap.sid;
    snprintf(entry.kind, sizeof(entry.kind), "%s", kind);
    entry.items = items;
    history_push(history, &entry);
    out_add(out, "SNAP %s S%d kind=%s stored=%lld saving=%lld",
            tokens->items[1], snap.sid, kind, snap.stored,
            snapshot_savings(&snap));
}
