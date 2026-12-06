#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>

#include "core.h"
#include "algo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char E_ARGS[] = "ERR ARGS";
static const char E_RANGE[] = "ERR RANGE";
static const char E_DUP[] = "ERR DUP";
static const char E_NOTFOUND[] = "ERR NOTFOUND";
static const char E_KIND[] = "ERR KIND";
static const char E_STATE[] = "ERR STATE";
static const char E_SNAP[] = "ERR SNAP";
static const char E_CMD[] = "ERR CMD";

void vault_init(Vault *v) {
    v->volumes = NULL;
    v->count = 0;
    v->cap = 0;
    v->next_vid = 1;
    v->hist_len = 0;
}

Vault *vault_create(void) {
    Vault *v = (Vault *)calloc(1, sizeof(Vault));
    if (v == NULL) {
        return NULL;
    }
    vault_init(v);
    return v;
}

void vault_free(Vault *v) {
    int i = 0;
    if (v == NULL) {
        return;
    }
    for (i = 0; i < v->count; i++) {
        free(v->volumes[i]->snaps);
        free(v->volumes[i]);
    }
    free(v->volumes);
    free(v);
}

Volume *vault_find(Vault *v, const char *vid) {
    long long num = 0;
    int i = 0;
    if (vid == NULL || strlen(vid) < 2) {
        return NULL;
    }
    if (vid[0] != 'V' && vid[0] != 'v') {
        return NULL;
    }
    if (!parse_uint(vid + 1, &num)) {
        return NULL;
    }
    for (i = 0; i < v->count; i++) {
        if (v->volumes[i]->num == (int)num) {
            return v->volumes[i];
        }
    }
    return NULL;
}

Volume *vault_find_name(Vault *v, const char *name) {
    int i = 0;
    for (i = 0; i < v->count; i++) {
        if (strcmp(v->volumes[i]->name, name) == 0) {
            return v->volumes[i];
        }
    }
    return NULL;
}

static Volume *alloc_volume(void) {
    Volume *vol = (Volume *)calloc(1, sizeof(Volume));
    if (vol == NULL) {
        return NULL;
    }
    vol->snaps = NULL;
    vol->count = 0;
    vol->cap = 0;
    return vol;
}

static int ensure_capacity(Volume *vol) {
    Snap *grown = NULL;
    int newcap = 0;
    if (vol->count < vol->cap) {
        return 1;
    }
    newcap = vol->cap == 0 ? 4 : vol->cap * 2;
    grown = (Snap *)realloc(vol->snaps, (size_t)newcap * sizeof(Snap));
    if (grown == NULL) {
        return 0;
    }
    vol->snaps = grown;
    vol->cap = newcap;
    return 1;
}

static void push_history(Vault *v, const char *op, const char *vid, int sid) {
    int i = 0;
    UndoRecord rec;
    if (v->hist_len >= HISTORY_CAP) {
        for (i = 1; i < HISTORY_CAP; i++) {
            v->history[i - 1] = v->history[i];
        }
        v->hist_len = HISTORY_CAP - 1;
    }
    strncpy(rec.op, op, sizeof(rec.op) - 1);
    rec.op[sizeof(rec.op) - 1] = '\0';
    strncpy(rec.vid, vid, sizeof(rec.vid) - 1);
    rec.vid[sizeof(rec.vid) - 1] = '\0';
    rec.sid = sid;
    v->history[v->hist_len] = rec;
    v->hist_len++;
}

static int cmp_volume(const void *a, const void *b) {
    const Volume *x = *(Volume *const *)a;
    const Volume *y = *(Volume *const *)b;
    return x->num - y->num;
}

static void sorted_list(Vault *v, Volume **list) {
    int i = 0;
    for (i = 0; i < v->count; i++) {
        list[i] = v->volumes[i];
    }
    qsort(list, (size_t)v->count, sizeof(Volume *), cmp_volume);
}

static int capture(Vault *v, Volume *vol, int is_full, long long items, Snap *result) {
    Snap snap;
    if (!ensure_capacity(vol)) {
        return 0;
    }
    snap.sid = vol->count + 1;
    snap.is_full = is_full;
    snap.items = items;
    snap.logical = items;
    snap.stored = stored_bytes(items, volume_ratio(vol));
    snap.parent = vol->count - 1;
    vol->snaps[vol->count] = snap;
    vol->count++;
    *result = snap;
    (void)v;
    return 1;
}

static long long total_snaps(Vault *v) {
    long long n = 0;
    int i = 0;
    for (i = 0; i < v->count; i++) {
        n += v->volumes[i]->count;
    }
    return n;
}

static int copy_upper(char *dst, const char *src, size_t cap) {
    size_t i = 0;
    for (i = 0; src[i] != '\0'; i++) {
        if (i + 1 >= cap) {
            return 0;
        }
        dst[i] = src[i];
        if (dst[i] >= 'a' && dst[i] <= 'z') {
            dst[i] = (char)(dst[i] - 'a' + 'A');
        }
    }
    dst[i] = '\0';
    return 1;
}

static int copy_lower(char *dst, const char *src, size_t cap) {
    size_t i = 0;
    for (i = 0; src[i] != '\0'; i++) {
        if (i + 1 >= cap) {
            return 0;
        }
        dst[i] = src[i];
        if (dst[i] >= 'A' && dst[i] <= 'Z') {
            dst[i] = (char)(dst[i] - 'A' + 'a');
        }
    }
    dst[i] = '\0';
    return 1;
}

static void fmt_capture(char *out, size_t cap, const char *cmd, const char *vid, const Snap *s) {
    const char *kind = snap_is_full(s) ? "full" : "incr";
    snprintf(out, cap, "%s %s S%d kind=%s stored=%lld saving=%lld", cmd, vid, s->sid, kind, s->stored, snap_savings(s));
}

static void do_create(Vault *v, char (*tok)[32], int ntok, char *out, size_t cap) {
    long long size = 0;
    long long comp = 0;
    char vid[16];
    Volume *vol = NULL;
    if (ntok != 4) {
        snprintf(out, cap, "%s", (const char *)E_ARGS);
        return;
    }
    if (strlen(tok[1]) > MAX_NAME_LEN) {
        snprintf(out, cap, "%s", (const char *)E_RANGE);
        return;
    }
    if (!parse_uint(tok[2], &size) || size > MAX_SIZE) {
        snprintf(out, cap, "%s", (const char *)E_RANGE);
        return;
    }
    if (!parse_uint(tok[3], &comp) || (comp != 0 && comp != 1)) {
        snprintf(out, cap, "%s", (const char *)E_RANGE);
        return;
    }
    if (vault_find_name(v, tok[1]) != NULL) {
        snprintf(out, cap, "%s", (const char *)E_DUP);
        return;
    }
    if (v->count >= v->cap) {
        int newcap = v->cap == 0 ? 4 : v->cap * 2;
        Volume **grown = (Volume **)realloc(v->volumes, (size_t)newcap * sizeof(Volume *));
        if (grown == NULL) {
            snprintf(out, cap, "%s", (const char *)E_CMD);
            return;
        }
        v->volumes = grown;
        v->cap = newcap;
    }
    vol = alloc_volume();
    if (vol == NULL) {
        snprintf(out, cap, "%s", (const char *)E_CMD);
        return;
    }
    snprintf(vid, sizeof(vid), "V%d", v->next_vid);
    strncpy(vol->vid, vid, sizeof(vol->vid) - 1);
    strncpy(vol->name, tok[1], MAX_NAME_LEN);
    vol->name[MAX_NAME_LEN] = '\0';
    vol->num = v->next_vid;
    vol->size = size;
    vol->comp = (int)comp;
    v->next_vid++;
    v->volumes[v->count] = vol;
    v->count++;
    push_history(v, "CREATE", vid, 0);
    snprintf(out, cap, "CREATE %s name=%s size=%lld comp=%lld gain=%lld", vid, tok[1], size, comp, compression_gain(size, volume_ratio(vol)));
}

static void do_backup(Vault *v, char (*tok)[32], int ntok, char *out, size_t cap) {
    Volume *vol = NULL;
    long long items = 0;
    Snap snap;
    if (ntok != 3) {
        snprintf(out, cap, "%s", (const char *)E_ARGS);
        return;
    }
    vol = vault_find(v, tok[1]);
    if (vol == NULL) {
        snprintf(out, cap, "%s", (const char *)E_NOTFOUND);
        return;
    }
    if (!parse_uint(tok[2], &items) || items > MAX_ITEMS) {
        snprintf(out, cap, "%s", (const char *)E_RANGE);
        return;
    }
    if (!capture(v, vol, vol->count == 0, items, &snap)) {
        snprintf(out, cap, "%s", (const char *)E_CMD);
        return;
    }
    push_history(v, "BACKUP", vol->vid, snap.sid);
    fmt_capture(out, cap, "BACKUP", vol->vid, &snap);
}

static void do_snap(Vault *v, char (*tok)[32], int ntok, char *out, size_t cap) {
    Volume *vol = NULL;
    long long items = 0;
    Snap snap;
    char kind[8];
    int is_full = 0;
    if (ntok != 4) {
        snprintf(out, cap, "%s", (const char *)E_ARGS);
        return;
    }
    vol = vault_find(v, tok[1]);
    if (vol == NULL) {
        snprintf(out, cap, "%s", (const char *)E_NOTFOUND);
        return;
    }
    if (!copy_lower(kind, tok[2], sizeof(kind)) || (strcmp(kind, "full") != 0 && strcmp(kind, "incr") != 0)) {
        snprintf(out, cap, "%s", (const char *)E_KIND);
        return;
    }
    if (!parse_uint(tok[3], &items) || items > MAX_ITEMS) {
        snprintf(out, cap, "%s", (const char *)E_RANGE);
        return;
    }
    is_full = strcmp(kind, "full") == 0;
    if (!is_full && !volume_has_full(vol)) {
        snprintf(out, cap, "%s", (const char *)E_STATE);
        return;
    }
    if (!capture(v, vol, is_full, items, &snap)) {
        snprintf(out, cap, "%s", (const char *)E_CMD);
        return;
    }
    push_history(v, "SNAP", vol->vid, snap.sid);
    fmt_capture(out, cap, "SNAP", vol->vid, &snap);
}

static void do_restore(Vault *v, char (*tok)[32], int ntok, char *out, size_t cap) {
    Volume *vol = NULL;
    long long sid = 0;
    long long cost = 0;
    long long ck = 0;
    const Snap *snap = NULL;
    int ok = 0;
    if (ntok != 3) {
        snprintf(out, cap, "%s", (const char *)E_ARGS);
        return;
    }
    vol = vault_find(v, tok[1]);
    if (vol == NULL) {
        snprintf(out, cap, "%s", (const char *)E_NOTFOUND);
        return;
    }
    if (!parse_uint(tok[2], &sid) || sid < 1 || sid > (long long)vol->count) {
        snprintf(out, cap, "%s", (const char *)E_SNAP);
        return;
    }
    snap = &vol->snaps[sid - 1];
    restore_cost(vol, sid, &cost);
    ck = checksum(cost, snap->logical);
    ok = (snap->stored > 0 || snap->is_full) ? 1 : 0;
    snprintf(out, cap, "RESTORE %s S%lld cost=%lld kind=%s ok=%d ck=%lld", vol->vid, sid, cost, snap->is_full ? "full" : "incr", ok, ck);
}

static void remove_volume(Vault *v, Volume *vol) {
    int i = 0;
    int j = 0;
    for (i = 0; i < v->count; i++) {
        if (v->volumes[i] == vol) {
            free(vol->snaps);
            free(vol);
            for (j = i + 1; j < v->count; j++) {
                v->volumes[j - 1] = v->volumes[j];
            }
            v->count--;
            return;
        }
    }
}

static void do_undo(Vault *v, char (*tok)[32], int ntok, char *out, size_t cap) {
    UndoRecord rec;
    (void)tok;
    Volume *vol = NULL;
    long long lim = 0;
    if (ntok != 1) {
        snprintf(out, cap, "%s", (const char *)E_ARGS);
        return;
    }
    if (v->hist_len == 0) {
        snprintf(out, cap, "UNDO empty");
        return;
    }
    v->hist_len--;
    rec = v->history[v->hist_len];
    vol = vault_find(v, rec.vid);
    if (vol == NULL) {
        snprintf(out, cap, "UNDO failed");
        return;
    }
    if (strcmp(rec.op, "CREATE") == 0) {
        remove_volume(v, vol);
        snprintf(out, cap, "UNDO ok");
    } else if (strcmp(rec.op, "BACKUP") == 0 || strcmp(rec.op, "SNAP") == 0) {
        lim = (long long)rec.sid - 1;
        if (vol->count > lim) {
            vol->count = (int)lim;
        }
        snprintf(out, cap, "UNDO ok");
    } else {
        snprintf(out, cap, "UNDO failed");
    }
}

static void do_list(Vault *v, char (*tok)[32], int ntok, char *out, size_t cap) {
    Volume *vol = NULL;
    long long limit = 0;
    long long cap_l = 0;
    long long logical = 0;
    long long stored = 0;
    long long shown = 0;
    long long idx = 0;
    size_t used = 0;
    size_t need = 0;
    if (ntok != 3) {
        snprintf(out, cap, "%s", (const char *)E_ARGS);
        return;
    }
    vol = vault_find(v, tok[1]);
    if (vol == NULL) {
        snprintf(out, cap, "%s", (const char *)E_NOTFOUND);
        return;
    }
    if (!parse_uint(tok[2], &limit)) {
        snprintf(out, cap, "%s", (const char *)E_RANGE);
        return;
    }
    if (!limit_clamp(limit, &cap_l)) {
        snprintf(out, cap, "%s", (const char *)E_RANGE);
        return;
    }
    volume_totals(vol, &logical, &stored);
    need = (size_t)snprintf(out, cap, "LIST %s n=%d total=%lld stored=%lld", vol->vid, vol->count, logical, stored);
    used = need < cap ? need : cap - 1;
    idx = (long long)vol->count - 1;
    while (idx >= 0 && shown < cap_l) {
        const Snap *s = &vol->snaps[idx];
        char label[16];
        snap_label(s, label, sizeof(label));
        snprintf(out + used, cap - used, "\n  S%d kind=%s label=%s stored=%lld saving=%lld", s->sid, s->is_full ? "full" : "incr", label, s->stored, snap_savings(s));
        used += strlen(out + used);
        idx -= 1;
        shown += 1;
    }
    if (shown < (long long)vol->count) {
        snprintf(out + used, cap - used, "\n  ... %lld more", (long long)vol->count - shown);
    }
}

static void do_stats(Vault *v, char (*tok)[32], int ntok, char *out, size_t cap) {
    Volume *best = NULL;
    (void)tok;
    Volume **list = NULL;
    long long logical = 0;
    long long stored = 0;
    size_t used = 0;
    int i = 0;
    if (ntok != 1) {
        snprintf(out, cap, "%s", (const char *)E_ARGS);
        return;
    }
    if (v->count > 0) {
        list = (Volume **)malloc((size_t)v->count * sizeof(Volume *));
        if (list == NULL) {
            snprintf(out, cap, "%s", (const char *)E_CMD);
            return;
        }
        sorted_list(v, list);
    }
    best = v->count > 0 ? rank_best(list, v->count) : NULL;
    for (i = 0; i < v->count; i++) {
        long long l = 0;
        long long s = 0;
        volume_totals(list[i], &l, &s);
        logical += l;
        stored += s;
    }
    snprintf(out, cap, "STATS volumes=%d snaps=%lld logical=%lld stored=%lld best=%s", v->count, total_snaps(v), logical, stored, best != NULL ? best->vid : "-");
    used = strlen(out);
    for (i = 0; i < v->count; i++) {
        long long l = 0;
        long long s = 0;
        const char *mark = (best != NULL && list[i] == best) ? "*" : "-";
        Volume *cur = list[i];
        volume_totals(cur, &l, &s);
        if (used < cap) {
            snprintf(out + used, cap - used, "\n  %s name=%s comp=%d snaps=%d logical=%lld saving=%lld %s", cur->vid, cur->name, cur->comp, cur->count, l, l - s, mark);
            used += strlen(out + used);
        }
    }
    free(list);
}

int engine_handle(Vault *v, const char *line, char *out, size_t cap) {
    char tok[MAX_TOKENS][32];
    int ntok = 0;
    char cmd[32];
    if (split_tokens(line, tok, &ntok) != 0) {
        snprintf(out, cap, "%s", (const char *)E_ARGS);
        return 1;
    }
    if (ntok == 0) {
        out[0] = '\0';
        return 0;
    }
    if (!copy_upper(cmd, tok[0], sizeof(cmd))) {
        snprintf(out, cap, "%s", (const char *)E_CMD);
        return 1;
    }
    if (strcmp(cmd, "CREATE") == 0) {
        do_create(v, tok, ntok, out, cap);
    } else if (strcmp(cmd, "BACKUP") == 0) {
        do_backup(v, tok, ntok, out, cap);
    } else if (strcmp(cmd, "SNAP") == 0) {
        do_snap(v, tok, ntok, out, cap);
    } else if (strcmp(cmd, "RESTORE") == 0) {
        do_restore(v, tok, ntok, out, cap);
    } else if (strcmp(cmd, "UNDO") == 0) {
        do_undo(v, tok, ntok, out, cap);
    } else if (strcmp(cmd, "LIST") == 0) {
        do_list(v, tok, ntok, out, cap);
    } else if (strcmp(cmd, "STATS") == 0) {
        do_stats(v, tok, ntok, out, cap);
    } else {
        snprintf(out, cap, "%s", (const char *)E_CMD);
    }
    return 1;
}
