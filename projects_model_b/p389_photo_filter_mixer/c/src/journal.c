#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

bool jrn_record_filter(Journal *journal, Registry *registry, const char *filter_id) {
    if (journal->count >= HISTORY_MAX) {
        return false;
    }
    Snapshot *snapshot = &journal->entries[journal->count];
    snapshot->is_filter = true;
    lex_copy_token(snapshot->key, filter_id);
    Filter *current = reg_find_filter(registry, filter_id);
    snapshot->existed = current != NULL;
    if (current != NULL) {
        snapshot->payload.filter = dom_clone_filter(current);
    }
    journal->count += 1;
    return true;
}

bool jrn_record_image(Journal *journal, Registry *registry, const char *image_id) {
    if (journal->count >= HISTORY_MAX) {
        return false;
    }
    Snapshot *snapshot = &journal->entries[journal->count];
    snapshot->is_filter = false;
    lex_copy_token(snapshot->key, image_id);
    Image *current = reg_find_image(registry, image_id);
    snapshot->existed = current != NULL;
    if (current != NULL) {
        snapshot->payload.image = dom_clone_image(current);
    }
    journal->count += 1;
    return true;
}

bool jrn_undo_one(Journal *journal, Registry *registry) {
    if (journal->count <= 0) {
        return false;
    }
    journal->count -= 1;
    Snapshot *snapshot = &journal->entries[journal->count];
    if (snapshot->is_filter) {
        reg_drop_filter(registry, snapshot->key);
        if (snapshot->existed) {
            reg_put_filter(registry, &snapshot->payload.filter);
        }
    } else {
        reg_drop_image(registry, snapshot->key);
        if (snapshot->existed) {
            reg_put_image(registry, &snapshot->payload.image);
        }
    }
    return true;
}

int jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    int undone = 0;
    while ((int64_t)undone < steps && jrn_undo_one(journal, registry)) {
        undone += 1;
    }
    return undone;
}
