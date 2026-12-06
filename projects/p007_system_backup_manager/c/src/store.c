#include "app.h"

void snapshot_init(Snapshot *snap, int sid, const char *kind, long long items,
                   long long logical, long long stored, int parent, const char *origin) {
    snap->sid = sid;
    snprintf(snap->kind, sizeof(snap->kind), "%s", kind);
    snap->items = items;
    snap->logical = logical;
    snap->stored = stored;
    snap->parent = parent;
    snprintf(snap->origin, sizeof(snap->origin), "%s", origin);
}

long long snapshot_savings(const Snapshot *snap) {
    return snap->logical - snap->stored;
}

void snapshot_label(const Snapshot *snap, char *buffer, size_t size) {
    if (strcmp(snap->kind, "full") == 0) {
        snprintf(buffer, size, "F");
        return;
    }
    snprintf(buffer, size, "I%d", snap->parent);
}

void volume_init(Volume *vol, const char *vid, const char *name, long long size, int comp) {
    snprintf(vol->vid, sizeof(vol->vid), "%s", vid);
    snprintf(vol->name, sizeof(vol->name), "%s", name);
    vol->size = size;
    vol->comp = comp;
    vol->snaps = NULL;
    vol->snap_count = 0;
    vol->snap_cap = 0;
}

int volume_ratio(const Volume *vol) {
    if (vol->comp == 1) {
        return 35;
    }
    return 0;
}

bool volume_has_full(const Volume *vol) {
    for (int i = 0; i < vol->snap_count; i += 1) {
        if (strcmp(vol->snaps[i].kind, "full") == 0) {
            return true;
        }
    }
    return false;
}

bool volume_push(Volume *vol, const Snapshot *snap) {
    if (vol->snap_count >= MAX_SNAPSHOTS) {
        return false;
    }
    if (vol->snap_count >= vol->snap_cap) {
        int next_cap = vol->snap_cap == 0 ? 8 : vol->snap_cap * 2;
        Snapshot *grown = (Snapshot *)realloc(vol->snaps,
                                              (size_t)next_cap * sizeof(Snapshot));
        if (grown == NULL) {
            return false;
        }
        vol->snaps = grown;
        vol->snap_cap = next_cap;
    }
    vol->snaps[vol->snap_count] = *snap;
    vol->snap_count += 1;
    return true;
}

void volume_truncate(Volume *vol, int sid) {
    while (vol->snap_count >= sid && vol->snap_count > 0) {
        vol->snap_count -= 1;
    }
}

void volume_free(Volume *vol) {
    free(vol->snaps);
    vol->snaps = NULL;
    vol->snap_count = 0;
    vol->snap_cap = 0;
}

void vault_init(Vault *vault) {
    vault->vols = NULL;
    vault->count = 0;
    vault->cap = 0;
    vault->next_vid = 1;
}

void vault_free(Vault *vault) {
    for (int i = 0; i < vault->count; i += 1) {
        volume_free(&vault->vols[i]);
    }
    free(vault->vols);
    vault->vols = NULL;
    vault->count = 0;
    vault->cap = 0;
}

void vault_alloc_vid(Vault *vault, char *buffer, size_t size) {
    snprintf(buffer, size, "V%d", vault->next_vid);
    vault->next_vid += 1;
}

Volume *vault_find(Vault *vault, const char *vid) {
    for (int i = 0; i < vault->count; i += 1) {
        if (strcmp(vault->vols[i].vid, vid) == 0) {
            return &vault->vols[i];
        }
    }
    return NULL;
}

Volume *vault_find_name(Vault *vault, const char *name) {
    for (int i = 0; i < vault->count; i += 1) {
        if (strcmp(vault->vols[i].name, name) == 0) {
            return &vault->vols[i];
        }
    }
    return NULL;
}

bool vault_remove(Vault *vault, const char *vid) {
    for (int i = 0; i < vault->count; i += 1) {
        if (strcmp(vault->vols[i].vid, vid) == 0) {
            volume_free(&vault->vols[i]);
            for (int j = i + 1; j < vault->count; j += 1) {
                vault->vols[j - 1] = vault->vols[j];
            }
            vault->count -= 1;
            return true;
        }
    }
    return false;
}

int vault_count_snaps(const Vault *vault) {
    int total = 0;
    for (int i = 0; i < vault->count; i += 1) {
        total += vault->vols[i].snap_count;
    }
    return total;
}

bool vault_add(Vault *vault, const Volume *vol) {
    if (vault->count >= MAX_VOLUMES) {
        return false;
    }
    if (vault->count >= vault->cap) {
        int next_cap = vault->cap == 0 ? 8 : vault->cap * 2;
        Volume *grown = (Volume *)realloc(vault->vols, (size_t)next_cap * sizeof(Volume));
        if (grown == NULL) {
            return false;
        }
        vault->vols = grown;
        vault->cap = next_cap;
    }
    vault->vols[vault->count] = *vol;
    vault->count += 1;
    return true;
}
