#include "app.h"

void record_place(Engine *engine, int index, const Cell *cells, int count) {
    if (engine->history_count == engine->history_capacity) {
        int next_capacity = engine->history_capacity * 2;
        HistoryEntry *grown = (HistoryEntry *)realloc(engine->history, (size_t)next_capacity * sizeof(HistoryEntry));
        if (grown == NULL) {
            return;
        }
        engine->history = grown;
        engine->history_capacity = next_capacity;
    }
    HistoryEntry *entry = &engine->history[engine->history_count];
    entry->piece_index = index;
    entry->cell_count = count;
    for (int i = 0; i < count; i++) {
        entry->cells[i] = cells[i];
    }
    engine->history_count++;
}

int history_depth(const Engine *engine) {
    return engine->history_count;
}

int undo_steps(Engine *engine, int steps) {
    if (steps < 1 || steps > engine->history_count) {
        return -1;
    }
    int done = 0;
    while (done < steps) {
        engine->history_count--;
        HistoryEntry *entry = &engine->history[engine->history_count];
        Piece *piece = &engine->pieces[entry->piece_index];
        for (int i = 0; i < entry->cell_count; i++) {
            int cx = entry->cells[i].x;
            int cy = entry->cells[i].y;
            engine->occupied[cy * engine->width + cx] = 0;
        }
        piece->placed = false;
        done++;
    }
    return engine->history_count;
}

void reset_history(Engine *engine) {
    engine->history_count = 0;
}
