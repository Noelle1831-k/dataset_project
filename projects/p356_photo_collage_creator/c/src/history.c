#include "app.h"

void history_clear(History *history) {
    history->count = 0;
}

void history_record_place_new(History *history, int tile_id) {
    if (history->count >= HISTORY_LIMIT) {
        return;
    }
    HistoryRecord *record = &history->records[history->count];
    record->kind = HISTORY_PLACE_NEW;
    record->tile_id = tile_id;
    record->has_tile = 0;
    history->count += 1;
}

void history_record_place_update(History *history, int tile_id,
                                 const Tile *previous) {
    if (history->count >= HISTORY_LIMIT) {
        return;
    }
    HistoryRecord *record = &history->records[history->count];
    record->kind = HISTORY_PLACE_UPDATE;
    record->tile_id = tile_id;
    record->has_tile = 1;
    record->tile = *previous;
    history->count += 1;
}

void history_record_remove(History *history, int tile_id,
                           const Tile *previous) {
    if (history->count >= HISTORY_LIMIT) {
        return;
    }
    HistoryRecord *record = &history->records[history->count];
    record->kind = HISTORY_REMOVE;
    record->tile_id = tile_id;
    record->has_tile = 1;
    record->tile = *previous;
    history->count += 1;
}

void history_undo(Store *store, History *history, char *out, size_t out_size) {
    if (history->count == 0) {
        snprintf(out, out_size, "ERR NO_HISTORY");
        return;
    }
    history->count -= 1;
    HistoryRecord record = history->records[history->count];
    if (record.kind == HISTORY_PLACE_NEW) {
        store_erase(store, record.tile_id);
        snprintf(out, out_size, "OK UNDO PLACE %d", record.tile_id);
        return;
    }
    if (record.kind == HISTORY_PLACE_UPDATE) {
        store_replace(store, &record.tile);
        snprintf(out, out_size, "OK UNDO PLACE %d", record.tile_id);
        return;
    }
    if (record.kind == HISTORY_REMOVE) {
        store_insert(store, &record.tile);
        snprintf(out, out_size, "OK UNDO REMOVE %d", record.tile_id);
        return;
    }
    snprintf(out, out_size, "ERR NO_HISTORY");
}
