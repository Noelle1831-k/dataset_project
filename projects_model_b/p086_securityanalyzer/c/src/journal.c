#include "common.h"

void jrn_init(Journal *jrn) {
    jrn->entries = NULL;
    jrn->count = 0;
    jrn->cap = 0;
}

void jrn_free(Journal *jrn) {
    free(jrn->entries);
    jrn->entries = NULL;
    jrn->count = 0;
    jrn->cap = 0;
}

static void jrn_push(Journal *jrn, int kind, const char *asset_id, const char *cve) {
    if (jrn->count >= jrn->cap) {
        int next = jrn->cap > 0 ? jrn->cap * 2 : 8;
        Entry *grown = realloc(jrn->entries, sizeof(Entry) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        jrn->entries = grown;
        jrn->cap = next;
    }
    Entry *entry = &jrn->entries[jrn->count++];
    memset(entry, 0, sizeof(Entry));
    entry->kind = kind;
    memcpy(entry->asset_id, asset_id, strlen(asset_id) + 1);
    if (cve != NULL) {
        memcpy(entry->cve, cve, strlen(cve) + 1);
    }
}

void jrn_record_register(Journal *jrn, const char *id) {
    jrn_push(jrn, 0, id, NULL);
}

void jrn_record_finding(Journal *jrn, const char *id, const char *cve) {
    jrn_push(jrn, 1, id, cve);
}

void jrn_record_patch(Journal *jrn, const char *id, const char *cve) {
    jrn_push(jrn, 2, id, cve);
}

int jrn_size(const Journal *jrn) {
    return jrn->count;
}

bool jrn_undo_last(Journal *jrn, Registry *reg) {
    if (jrn->count == 0) {
        return false;
    }
    Entry entry = jrn->entries[--jrn->count];
    if (entry.kind == 0) {
        reg_remove(reg, entry.asset_id);
        return true;
    }
    Asset *asset = reg_find(reg, entry.asset_id);
    if (asset == NULL) {
        return false;
    }
    if (entry.kind == 1) {
        return dom_asset_erase(asset, entry.cve);
    }
    Finding *finding = dom_asset_find(asset, entry.cve);
    if (finding == NULL) {
        return false;
    }
    finding->open = true;
    return true;
}

int jrn_rollback(Journal *jrn, Registry *reg, int count) {
    int done = 0;
    while (done < count) {
        if (!jrn_undo_last(jrn, reg)) {
            break;
        }
        done++;
    }
    return done;
}
