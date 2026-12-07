#include "app.h"

Hero make_hero(const char *id, const char *name, long long power, long long energy) {
    Hero hero;
    memset(&hero, 0, sizeof(hero));
    snprintf(hero.id, sizeof(hero.id), "%s", id);
    snprintf(hero.name, sizeof(hero.name), "%s", name);
    hero.power = power;
    hero.energy = energy;
    hero.wins = 0;
    hero.losses = 0;
    hero.score = 0;
    hero.streak = 0;
    hero.active = 1;
    return hero;
}

void store_init(Store *store) {
    store->count = 0;
    store->epoch = 0;
}

void store_reset(Store *store) {
    store->count = 0;
    store->epoch += 1;
}

void store_snapshot(const Store *store, Snapshot *snapshot) {
    snapshot->count = store->count;
    for (int i = 0; i < store->count; i += 1) {
        snapshot->heroes[i] = store->heroes[i];
    }
}

void store_restore(Store *store, const Snapshot *snapshot) {
    store->count = snapshot->count;
    for (int i = 0; i < snapshot->count; i += 1) {
        store->heroes[i] = snapshot->heroes[i];
    }
    store->epoch += 1;
}

Hero *store_get(Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->heroes[i].id, id) == 0) {
            return &store->heroes[i];
        }
    }
    return NULL;
}

int store_add(Store *store, const Hero *hero) {
    if (store->count >= MAX_HEROES) {
        return 0;
    }
    if (store_get(store, hero->id) != NULL) {
        return 0;
    }
    store->heroes[store->count] = *hero;
    store->count += 1;
    return 1;
}

int store_active(Store *store, Hero **out, int capacity) {
    int found = 0;
    for (int i = 0; i < store->count && found < capacity; i += 1) {
        if (store->heroes[i].active) {
            out[found] = &store->heroes[i];
            found += 1;
        }
    }
    return found;
}

int store_count(const Store *store) {
    return store->count;
}
