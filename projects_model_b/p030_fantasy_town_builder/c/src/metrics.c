#include "common.h"

void met_summary(const Engine *engine, Out *out) {
    out_add(out, "SUMMARY tick=%" PRId64 " buildings=%d gold=%" PRId64
            " mana=%" PRId64 " wood=%" PRId64 " pop=%" PRId64
            " happy=%" PRId64 " prosperity=%" PRId64 "\n",
            engine->state.tick, engine->registry.count, engine->state.gold,
            engine->state.mana, engine->state.wood, engine->state.population,
            engine->state.happiness, dom_prosperity(&engine->state, &engine->registry));
}

void met_inspect(const Building *item, Out *out) {
    i64 upkeep_gold = 0, upkeep_mana = 0;
    dom_upkeep(item, &upkeep_gold, &upkeep_mana);
    out_add(out, "BUILDING id=%s type=%s tier=%" PRId64 " x=%" PRId64
            " y=%" PRId64 " value=%" PRId64 " upkeep_gold=%" PRId64
            " upkeep_mana=%" PRId64 " invested_gold=%" PRId64 "\n",
            item->id, item->type, item->tier, item->x, item->y, dom_value(item),
            upkeep_gold, upkeep_mana, item->invested_gold);
}

void met_list_row(i64 position, const Building *item, Out *out) {
    out_add(out, "ROW rank=%" PRId64 " id=%s type=%s tier=%" PRId64
            " value=%" PRId64 " x=%" PRId64 " y=%" PRId64 "\n",
            position, item->id, item->type, item->tier, dom_value(item),
            item->x, item->y);
}

void met_rank_row(i64 position, const Building *item, Out *out) {
    out_add(out, "RANK pos=%" PRId64 " id=%s value=%" PRId64 " tier=%" PRId64
            " type=%s\n", position, item->id, dom_value(item), item->tier,
            item->type);
}

static int compare_values(const void *left, const void *right) {
    i64 a = *(const i64 *)left;
    i64 b = *(const i64 *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_statistics(const Registry *registry, Out *out) {
    i64 values[TOWN_MAX_BUILDINGS];
    int count = 0;
    for (int index = 0; index < registry->count; index++) {
        values[count++] = dom_value(&registry->items[index]);
    }
    qsort(values, (size_t)count, sizeof(i64), compare_values);
    if (count == 0) {
        out_add(out, "STATS n=0 total=0 mean_x100=0 median=0 p90=0 min=0 max=0\n");
        return;
    }
    i64 total = 0;
    for (int index = 0; index < count; index++) {
        total += values[index];
    }
    i64 mean = total * 100 / count;
    i64 median = values[count / 2];
    if (count % 2 == 0) {
        median = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    i64 p90 = values[(count - 1) * 90 / 100];
    out_add(out, "STATS n=%d total=%" PRId64 " mean_x100=%" PRId64
            " median=%" PRId64 " p90=%" PRId64 " min=%" PRId64
            " max=%" PRId64 "\n", count, total, mean, median, p90,
            values[0], values[count - 1]);
}
