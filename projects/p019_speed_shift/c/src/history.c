#include "app.h"

static long long best_for_car(const Engine *engine, const char *car_id) {
    long long best = 0;
    for (int i = 0; i < engine->race_count; i += 1) {
        if (strcmp(engine->races[i].car, car_id) == 0) {
            if (engine->races[i].score > best) {
                best = engine->races[i].score;
            }
        }
    }
    return best;
}

void history_record(Engine *engine, const char *kind, const char *id) {
    if (engine->history_count >= MAX_HISTORY) {
        memmove(&engine->history[0], &engine->history[1],
                sizeof(HistoryEntry) * (size_t)(MAX_HISTORY - 1));
        engine->history_count = MAX_HISTORY - 1;
    }
    HistoryEntry *entry = &engine->history[engine->history_count];
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->id, sizeof(entry->id), "%s", id);
    engine->history_count += 1;
}

bool history_undo(Engine *engine, char *kind_out, char *id_out) {
    if (engine->history_count == 0) {
        return false;
    }
    HistoryEntry *entry = &engine->history[engine->history_count - 1];
    snprintf(kind_out, MAX_ID_LEN + 1, "%s", entry->kind);
    snprintf(id_out, MAX_ID_LEN + 1, "%s", entry->id);
    engine->history_count -= 1;
    if (strcmp(entry->kind, "CAR") == 0) {
        if (engine->car_count > 0) {
            engine->car_count -= 1;
        }
        return true;
    }
    if (strcmp(entry->kind, "TRACK") == 0) {
        if (engine->track_count > 0) {
            engine->track_count -= 1;
        }
        return true;
    }
    if (engine->race_count > 0) {
        Race *race = &engine->races[engine->race_count - 1];
        int car_index = store_find_car(engine, race->car);
        int track_index = store_find_track(engine, race->track);
        engine->race_count -= 1;
        engine->next_race -= 1;
        if (car_index >= 0) {
            Car *car = &engine->cars[car_index];
            car->races -= 1;
            car->wear -= race->wear;
            car->time -= race->time;
            car->best = best_for_car(engine, race->car);
        }
        if (track_index >= 0) {
            Track *track = &engine->tracks[track_index];
            track->runs -= 1;
        }
    }
    return true;
}

int cmd_undo(Engine *engine, char **tokens, int count, Output *out, char *err) {
    (void)tokens;
    if (count > 1) {
        strcpy(err, "EXTRA_ARGS");
        return CMD_ERR;
    }
    char kind[MAX_ID_LEN + 1];
    char ident[MAX_ID_LEN + 1];
    if (!history_undo(engine, kind, ident)) {
        strcpy(err, "EMPTY_HISTORY");
        return CMD_ERR;
    }
    out_reset(out);
    char buffer[MAX_LINE_LEN];
    snprintf(buffer, sizeof(buffer), "OK UNDO %s %s depth=%d", kind, ident, engine->history_count);
    out_add(out, buffer);
    return CMD_OK;
}
