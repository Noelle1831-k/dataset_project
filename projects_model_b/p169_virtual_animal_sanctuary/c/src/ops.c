#include "common.h"

StatusCode ops_conservation(const Registry *registry, int64_t *out)
{
    int64_t total = reg_size(registry);
    if (total <= 0) {
        *out = 0;
        return ST_OK;
    }
    *out = registry->released * CONSERVATION_SCALE / total;
    return ST_OK;
}

StatusCode ops_rescue(Engine *engine, const char *ident, const char *species,
                      const char *habitat, int64_t health, char *out, size_t out_len)
{
    Registry *registry = engine->registry;
    Animal animal;
    Snapshot snap;

    if (reg_find(registry, ident) >= 0) {
        return ST_DUP;
    }
    if (registry->count >= MAX_ANIMALS) {
        return ST_CAPACITY;
    }
    if (reg_occupancy(registry, habitat) >= dom_capacity(habitat)) {
        return ST_CAPACITY;
    }
    animal = dom_build_animal(ident, species, habitat, health);
    reg_snapshot(registry, &snap);
    jrn_record(engine->journal, &snap);
    if (!reg_add(registry, &animal)) {
        return ST_CAPACITY;
    }
    snprintf(out, out_len,
             "OK RESCUE id=%s species=%s habitat=%s wellness=%" PRId64
             " health=%" PRId64,
             animal.ident, animal.species, animal.habitat,
             animal.wellness, animal.health);
    return ST_OK;
}

StatusCode ops_care(Engine *engine, const char *ident, const char *kind, int64_t units,
                    char *out, size_t out_len)
{
    Registry *registry = engine->registry;
    Snapshot snap;
    int index = reg_find(registry, ident);

    if (index < 0) {
        return ST_NOT_FOUND;
    }
    if (registry->animals[index].status != STATUS_ACTIVE) {
        return ST_STATE;
    }
    reg_snapshot(registry, &snap);
    jrn_record(engine->journal, &snap);
    dom_apply_care(&registry->animals[index], kind, units);
    snprintf(out, out_len,
             "OK CARE id=%s wellness=%" PRId64 " health=%" PRId64
             " units=%" PRId64 " care=%" PRId64,
             registry->animals[index].ident,
             registry->animals[index].wellness,
             registry->animals[index].health,
             units,
             registry->animals[index].care_units);
    return ST_OK;
}

StatusCode ops_release(Engine *engine, const char *ident, char *out, size_t out_len)
{
    Registry *registry = engine->registry;
    Snapshot snap;
    int64_t conservation = 0;
    int index = reg_find(registry, ident);

    if (index < 0) {
        return ST_NOT_FOUND;
    }
    if (!dom_can_release(&registry->animals[index])) {
        return ST_STATE;
    }
    reg_snapshot(registry, &snap);
    jrn_record(engine->journal, &snap);
    if (!reg_mark_released(registry, index)) {
        return ST_STATE;
    }
    ops_conservation(registry, &conservation);
    snprintf(out, out_len, "OK RELEASE id=%s status=%s conservation=%" PRId64,
             registry->animals[index].ident,
             registry->animals[index].status == STATUS_RELEASED ? "released" : "active",
             conservation);
    return ST_OK;
}
