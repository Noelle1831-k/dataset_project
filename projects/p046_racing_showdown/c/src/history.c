#include "app.h"

void timeline_push(Timeline *timeline, const Outcome *outcome) {
    if (!outcome->has_record) {
        return;
    }
    if (timeline->count == timeline->cap) {
        size_t next = timeline->cap == 0 ? 8 : timeline->cap * 2;
        Record *grown =
            (Record *)realloc(timeline->items, next * sizeof(Record));
        if (grown == NULL) {
            return;
        }
        timeline->items = grown;
        timeline->cap = next;
    }
    timeline->items[timeline->count] = outcome->record;
    timeline->count += 1;
}

const char *timeline_undo(Timeline *timeline, Garage *garage) {
    static char action[16];
    if (timeline->count == 0) {
        action[0] = '\0';
        return action;
    }
    timeline->count -= 1;
    Record record = timeline->items[timeline->count];
    snprintf(action, sizeof(action), "%s", record.action);
    if (strcmp(record.action, "CAR") == 0) {
        garage_remove(garage, record.id);
        garage_drop_races(garage, record.id);
    } else if (strcmp(record.action, "UPGRADE") == 0) {
        Car *car = garage_get(garage, record.id);
        if (car != NULL) {
            car->level = record.prev;
        }
    } else if (strcmp(record.action, "RACE") == 0) {
        RaceEntry dropped;
        garage_pop_race(garage, &dropped);
    } else if (strcmp(record.action, "FEAT") == 0) {
        Car *car = garage_get(garage, record.id);
        if (car != NULL) {
            car->power = record.power;
            car->grip = record.grip;
            car->slots = record.slots;
        }
    }
    return action;
}

void timeline_free(Timeline *timeline) {
    free(timeline->items);
    timeline->items = NULL;
    timeline->count = 0;
    timeline->cap = 0;
}
