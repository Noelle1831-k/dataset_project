#include "common.h"

bool jrn_init(Journal *jrn, size_t limit) {
    if (limit == 0) {
        limit = 1;
    }
    jrn->entries = (JournalEntry *)malloc(limit * sizeof(JournalEntry));
    jrn->count = 0;
    jrn->limit = limit;
    return jrn->entries != NULL;
}

void jrn_free(Journal *jrn) {
    free(jrn->entries);
    jrn->entries = NULL;
    jrn->count = 0;
    jrn->limit = 0;
}

static void jrn_push(Journal *jrn, const JournalEntry *entry) {
    if (jrn->count >= jrn->limit) {
        memmove(&jrn->entries[0], &jrn->entries[1], (jrn->limit - 1) * sizeof(JournalEntry));
        jrn->count = jrn->limit - 1;
    }
    jrn->entries[jrn->count] = *entry;
    jrn->count++;
}

void jrn_record_register(Journal *jrn, int64_t pid) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_REGISTER;
    entry.pid = pid;
    jrn_push(jrn, &entry);
}

void jrn_record_update(Journal *jrn, const Player *player) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_UPDATE;
    entry.pid = player->pid;
    entry.score = player->score;
    entry.plays = player->plays;
    jrn_push(jrn, &entry);
}

void jrn_record_remove(Journal *jrn, const Player *player) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_REMOVE;
    entry.pid = player->pid;
    entry.score = player->score;
    entry.plays = player->plays;
    snprintf(entry.name, sizeof(entry.name), "%s", player->name);
    snprintf(entry.game, sizeof(entry.game), "%s", player->game);
    jrn_push(jrn, &entry);
}

size_t jrn_depth(const Journal *jrn) {
    return jrn->count;
}

int64_t jrn_revert(Journal *jrn, int64_t count, Registry *reg) {
    int64_t applied = 0;
    while (applied < count && jrn->count > 0) {
        JournalEntry entry = jrn->entries[jrn->count - 1];
        jrn->count--;
        if (entry.kind == JRN_REGISTER) {
            reg_remove(reg, entry.pid, NULL);
        } else if (entry.kind == JRN_UPDATE) {
            Player *player = reg_find(reg, entry.pid);
            if (player != NULL) {
                player->score = entry.score;
                player->plays = entry.plays;
            }
        } else {
            reg_restore(reg, &entry);
        }
        applied++;
    }
    reg->rollbacks += applied;
    return applied;
}
