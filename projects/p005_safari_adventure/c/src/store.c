#include "app.h"

void init_engine(Engine *engine) {
    memset(engine, 0, sizeof(Engine));
    copy_text(engine->terrain, sizeof(engine->terrain), "savanna");
}

void reset_state(Engine *engine) {
    engine->initialized = 0;
    copy_text(engine->terrain, sizeof(engine->terrain), "savanna");
    engine->day = 0;
    engine->water = 0;
    engine->supplies = 0;
    engine->animal_count = 0;
    engine->history_count = 0;
}

Animal *find_animal(Engine *engine, const char *id) {
    for (int index = 0; index < engine->animal_count; index += 1) {
        if (strcmp(engine->animals[index].id, id) == 0) {
            return &engine->animals[index];
        }
    }
    return NULL;
}

const Animal *find_const_animal(const Engine *engine, const char *id) {
    for (int index = 0; index < engine->animal_count; index += 1) {
        if (strcmp(engine->animals[index].id, id) == 0) {
            return &engine->animals[index];
        }
    }
    return NULL;
}

void add_animal(Engine *engine, const Animal *animal) {
    if (engine->animal_count < MAX_ANIMALS) {
        engine->animals[engine->animal_count] = *animal;
        engine->animal_count += 1;
    }
}

int remove_animal(Engine *engine, const char *id) {
    for (int index = 0; index < engine->animal_count; index += 1) {
        if (strcmp(engine->animals[index].id, id) == 0) {
            for (int next = index + 1; next < engine->animal_count; next += 1) {
                engine->animals[next - 1] = engine->animals[next];
            }
            engine->animal_count -= 1;
            return 1;
        }
    }
    return 0;
}

static int compare_id(const void *left, const void *right) {
    const Animal *a = (const Animal *)left;
    const Animal *b = (const Animal *)right;
    return strcmp(a->id, b->id);
}

int sorted_animals(const Engine *engine, Animal *out, int cap) {
    int count = engine->animal_count;
    if (count > cap) {
        count = cap;
    }
    for (int index = 0; index < count; index += 1) {
        out[index] = engine->animals[index];
    }
    qsort(out, (size_t)count, sizeof(Animal), compare_id);
    return count;
}

int tracked_count(const Engine *engine) {
    int total = 0;
    for (int index = 0; index < engine->animal_count; index += 1) {
        if (engine->animals[index].tracked) {
            total += 1;
        }
    }
    return total;
}

int total_score(const Engine *engine) {
    int total = 0;
    for (int index = 0; index < engine->animal_count; index += 1) {
        total += engine->animals[index].score;
    }
    return total;
}

void clone_snapshot(const Engine *engine, Snapshot *snap) {
    copy_text(snap->terrain, sizeof(snap->terrain), engine->terrain);
    snap->day = engine->day;
    snap->water = engine->water;
    snap->supplies = engine->supplies;
    snap->animal_count = engine->animal_count;
    for (int index = 0; index < engine->animal_count; index += 1) {
        snap->animals[index] = engine->animals[index];
    }
}

void restore_snapshot(Engine *engine, const Snapshot *snap) {
    copy_text(engine->terrain, sizeof(engine->terrain), snap->terrain);
    engine->day = snap->day;
    engine->water = snap->water;
    engine->supplies = snap->supplies;
    engine->animal_count = snap->animal_count;
    for (int index = 0; index < snap->animal_count; index += 1) {
        engine->animals[index] = snap->animals[index];
    }
    engine->initialized = 1;
}
