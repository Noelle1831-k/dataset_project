#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

Clip *reg_find(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

Clip *reg_add(Registry *reg, const char *id, int64_t frames, int64_t duration_ms, Error *err) {
    if (reg->count >= REG_MAX_CLIPS) {
        lex_set_error(err, "LIMIT", "");
        return NULL;
    }
    if (reg_find(reg, id) != NULL) {
        lex_set_error(err, "DUP_ID", id);
        return NULL;
    }
    Clip *slot = &reg->items[reg->count];
    if (!dom_clip_init(slot, id, frames, duration_ms)) {
        lex_set_error(err, "MEM", "");
        return NULL;
    }
    reg->count += 1;
    reg->adds += 1;
    return slot;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) != 0) {
            continue;
        }
        dom_clip_free(&reg->items[i]);
        memmove(&reg->items[i], &reg->items[i + 1],
                sizeof(Clip) * (size_t)(reg->count - i - 1));
        reg->count -= 1;
        reg->deletes += 1;
        return true;
    }
    return false;
}

int reg_size(const Registry *reg) {
    return reg->count;
}

int64_t reg_total_marks(const Registry *reg) {
    int64_t total = 0;
    for (int i = 0; i < reg->count; ++i) {
        total += reg->items[i].mark_count;
    }
    return total;
}

void reg_note(Registry *reg, const char *event) {
    if (strcmp(event, "adds") == 0) {
        reg->adds += 1;
    } else if (strcmp(event, "marks") == 0) {
        reg->marks += 1;
    } else if (strcmp(event, "deletes") == 0) {
        reg->deletes += 1;
    } else if (strcmp(event, "rollbacks") == 0) {
        reg->rollbacks += 1;
    }
}
