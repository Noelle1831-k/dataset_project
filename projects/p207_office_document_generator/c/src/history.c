#include "app.h"

void history_init(History *history) {
    history->items = NULL;
    history->depth = 0;
    history->capacity = 0;
}

void history_free(History *history) {
    if (history->items != NULL) {
        free(history->items);
    }
    history->items = NULL;
    history->depth = 0;
    history->capacity = 0;
}

int history_push(History *history, const HistoryEntry *entry) {
    if (history->depth >= history->capacity) {
        int next = history->capacity == 0 ? 4 : history->capacity * 2;
        HistoryEntry *grown = (HistoryEntry *)realloc(history->items,
                                                      (size_t)next * sizeof(HistoryEntry));
        if (grown == NULL) {
            return 0;
        }
        history->items = grown;
        history->capacity = next;
    }
    history->items[history->depth] = *entry;
    history->depth += 1;
    return 1;
}

int history_capture(State *state, const char *verb, char tokens[][MAX_TOKEN], int count,
                    HistoryEntry *entry) {
    memset(entry, 0, sizeof(HistoryEntry));
    copy_text(entry->label, verb, MAX_TYPE);
    if (strcmp(verb, "DOC") == 0) {
        entry->kind = 0;
        if (count > 1) {
            copy_text(entry->doc_id, tokens[1], MAX_ID);
        }
        return 1;
    }
    if (count < 2) {
        return 0;
    }
    copy_text(entry->doc_id, tokens[1], MAX_ID);
    if (strcmp(verb, "ADD") == 0) {
        entry->kind = 1;
        if (count > 2) {
            copy_text(entry->sec_id, tokens[2], MAX_ID);
        }
        return 1;
    }
    Doc *doc = find_doc(state, tokens[1]);
    if (strcmp(verb, "EDIT") == 0) {
        entry->kind = 2;
        if (count > 2) {
            copy_text(entry->sec_id, tokens[2], MAX_ID);
        }
        Block *block = find_block(doc, tokens[2]);
        if (block != NULL) {
            entry->prev_units = block->units;
        }
        return 1;
    }
    if (strcmp(verb, "DEL") == 0) {
        entry->kind = 3;
        if (count > 2) {
            copy_text(entry->sec_id, tokens[2], MAX_ID);
        }
        Block *block = find_block(doc, tokens[2]);
        if (block != NULL) {
            entry->block = *block;
            entry->index = (int)(block - doc->blocks);
        } else {
            entry->index = -1;
        }
        return 1;
    }
    if (strcmp(verb, "LAYOUT") == 0) {
        entry->kind = 4;
        if (doc != NULL) {
            copy_text(entry->prev_style, doc->style, MAX_STYLE);
        }
        return 1;
    }
    return 0;
}

int history_undo(History *history, State *state, const char **label) {
    if (history->depth <= 0) {
        return 0;
    }
    history->depth -= 1;
    HistoryEntry *entry = &history->items[history->depth];
    *label = entry->label;
    if (entry->kind == 0) {
        remove_doc(state, entry->doc_id);
        return 1;
    }
    Doc *doc = find_doc(state, entry->doc_id);
    if (doc == NULL) {
        return 1;
    }
    if (entry->kind == 1) {
        Block *block = find_block(doc, entry->sec_id);
        if (block != NULL) {
            int index = (int)(block - doc->blocks);
            int j = index;
            while (j < doc->block_count - 1) {
                doc->blocks[j] = doc->blocks[j + 1];
                j += 1;
            }
            doc->block_count -= 1;
        }
        return 1;
    }
    if (entry->kind == 2) {
        Block *block = find_block(doc, entry->sec_id);
        if (block != NULL && entry->prev_units > 0) {
            block->units = entry->prev_units;
        }
        return 1;
    }
    if (entry->kind == 3) {
        if (entry->index < 0 || doc->block_count >= MAX_BLOCKS) {
            return 1;
        }
        int index = entry->index;
        if (index > doc->block_count) {
            index = doc->block_count;
        }
        int j = doc->block_count;
        while (j > index) {
            doc->blocks[j] = doc->blocks[j - 1];
            j -= 1;
        }
        doc->blocks[index] = entry->block;
        doc->block_count += 1;
        return 1;
    }
    if (entry->kind == 4) {
        copy_text(doc->style, entry->prev_style, MAX_STYLE);
    }
    return 1;
}

int history_depth(const History *history) {
    return history->depth;
}
