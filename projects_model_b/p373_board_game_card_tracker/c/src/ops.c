#include "common.h"

StatusCode ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
    engine->tick = 0;
    return ST_OK;
}

StatusCode ops_register(OperationEngine *engine, const TokenList *tokens,
                        size_t start, Lines *lines) {
    Card card;
    StatusCode status = dom_build(tokens, start, &card);
    if (status != ST_OK) return status;
    status = reg_add(engine->registry, &card);
    if (status != ST_OK) return status;
    status = jrn_register(engine->journal, card.id);
    if (status != ST_OK) return status;
    engine->tick++;
    char text[LINE_TEXT];
    snprintf(text, sizeof(text), "OK REGISTER id=%s tick=%" PRId64, card.id, engine->tick);
    return lines_add(lines, text) ? ST_OK : ST_STATE;
}

StatusCode ops_update(OperationEngine *engine, const TokenList *tokens,
                      size_t start, Lines *lines) {
    if (tokens->count - start != 3) {
        return ST_SYNTAX;
    }
    const Card *found = NULL;
    StatusCode status = reg_find(engine->registry, tokens->items[start], &found);
    if (status != ST_OK) return status;
    Card old_card = *found;
    Card changed;
    status = dom_apply(&old_card, tokens->items[start + 1], tokens->items[start + 2], &changed);
    if (status != ST_OK) return status;
    status = reg_replace(engine->registry, &changed);
    if (status != ST_OK) return status;
    status = jrn_update(engine->journal, &old_card);
    if (status != ST_OK) return status;
    engine->tick++;
    char text[LINE_TEXT];
    snprintf(text, sizeof(text), "OK UPDATE id=%s tick=%" PRId64, old_card.id, engine->tick);
    return lines_add(lines, text) ? ST_OK : ST_STATE;
}

StatusCode ops_remove(OperationEngine *engine, const TokenList *tokens,
                      size_t start, Lines *lines) {
    if (tokens->count - start != 1) {
        return ST_SYNTAX;
    }
    Card removed;
    StatusCode status = reg_remove(engine->registry, tokens->items[start], &removed);
    if (status != ST_OK) return status;
    status = jrn_remove(engine->journal, &removed);
    if (status != ST_OK) return status;
    engine->tick++;
    char text[LINE_TEXT];
    snprintf(text, sizeof(text), "OK REMOVE id=%s tick=%" PRId64, removed.id, engine->tick);
    return lines_add(lines, text) ? ST_OK : ST_STATE;
}

static StatusCode undo_entry(OperationEngine *engine, const JournalEntry *entry) {
    if (entry->kind == JRN_REGISTER) {
        Card removed;
        return reg_remove(engine->registry, entry->card_id, &removed);
    }
    if (entry->kind == JRN_UPDATE && entry->has_card) {
        return reg_replace(engine->registry, &entry->card);
    }
    if (entry->kind == JRN_REMOVE && entry->has_card) {
        return reg_add(engine->registry, &entry->card);
    }
    return ST_STATE;
}

StatusCode ops_rollback(OperationEngine *engine, const TokenList *tokens,
                        size_t start, Lines *lines) {
    if (tokens->count - start != 1) {
        return ST_SYNTAX;
    }
    int64_t steps = 0;
    StatusCode status = lex_decode_int(tokens->items[start], 1, 100000, &steps);
    if (status != ST_OK) return status;
    if (jrn_depth(engine->journal) == 0) {
        return ST_EMPTY;
    }
    if ((size_t)steps > jrn_depth(engine->journal)) {
        return ST_STATE;
    }
    JournalEntry *undo = (JournalEntry *)malloc((size_t)steps * sizeof(JournalEntry));
    if (undo == NULL) {
        return ST_STATE;
    }
    status = jrn_replay(engine->journal, (size_t)steps, undo);
    if (status == ST_OK) {
        for (int64_t index = 0; index < steps; index++) {
            status = undo_entry(engine, &undo[index]);
            if (status != ST_OK) break;
        }
    }
    free(undo);
    if (status != ST_OK) return status;
    if (engine->tick >= steps) {
        engine->tick -= steps;
    } else {
        engine->tick = 0;
    }
    char text[LINE_TEXT];
    snprintf(text, sizeof(text), "OK ROLLBACK steps=%" PRId64 " tick=%" PRId64,
             steps, engine->tick);
    return lines_add(lines, text) ? ST_OK : ST_STATE;
}
