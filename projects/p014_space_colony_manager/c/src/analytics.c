#include "app.h"

#include <stdarg.h>

typedef struct {
    long long alloys;
    long long energy;
    long long science;
    long long food;
    long long upkeep;
} Totals;

static void append_line(char *out, size_t cap, size_t *used, const char *format, ...) {
    va_list args;
    if (*used >= cap - 1) {
        return;
    }
    va_start(args, format);
    int written = vsnprintf(out + *used, cap - *used, format, args);
    va_end(args);
    if (written > 0) {
        *used += (size_t)written;
        if (*used >= cap) {
            *used = cap - 1;
        }
    }
}

static Totals totals_for(const Colony *colony, const Structure *items, int count) {
    Totals totals = {0, 0, 0, 0, 0};
    for (int index = 0; index < count; index += 1) {
        long long output = structure_output(colony, &items[index]);
        if (items[index].kind == KIND_MINE) {
            totals.alloys += output;
        } else if (items[index].kind == KIND_REACTOR) {
            totals.energy += output;
        } else if (items[index].kind == KIND_LAB) {
            totals.science += output;
        } else if (items[index].kind == KIND_FARM) {
            totals.food += output;
        }
        totals.upkeep += items[index].level;
    }
    return totals;
}

void render_report(const Colony *colony, int kind, char *out, size_t cap) {
    Structure visible[MAX_STRUCTURES];
    int counts[5];
    int low = 0;
    int high = 0;
    size_t used = 0;
    int shown = rank_structures(colony, kind, visible);
    type_counts(colony, counts);
    level_extremes(visible, shown, &low, &high);
    int level_sum = level_total(visible, shown);
    int average = shown > 0 ? level_sum / shown : 0;
    Totals totals = totals_for(colony, visible, shown);
    int top_id = shown > 0 ? visible[0].id : 0;
    out[0] = '\0';
    append_line(out, cap, &used, "COLONY %s TURN %lld\n", colony->planet, colony->turn);
    append_line(out, cap, &used,
        "RES credits=%lld alloys=%lld energy=%lld science=%lld food=%lld pop=%d/%d\n",
        colony->credits, colony->alloys, colony->energy, colony->science,
        colony->food, colony->pop, colony_capacity(colony));
    append_line(out, cap, &used, "STRUCTS total=%d shown=%d\n", colony->nstructs, shown);
    append_line(out, cap, &used, "TYPES hab=%d lab=%d mine=%d reactor=%d farm=%d\n",
        counts[KIND_HAB], counts[KIND_LAB], counts[KIND_MINE],
        counts[KIND_REACTOR], counts[KIND_FARM]);
    append_line(out, cap, &used,
        "TOTAL prod_alloys=%lld prod_energy=%lld prod_science=%lld prod_food=%lld upkeep=%lld\n",
        totals.alloys, totals.energy, totals.science, totals.food, totals.upkeep);
    append_line(out, cap, &used,
        "STAT avg_level=%d min_level=%d max_level=%d top_id=%d total_levels=%d\n",
        average, low, high, top_id, colony_total_levels(colony));
    append_line(out, cap, &used, "LIST\n");
    for (int index = 0; index < shown; index += 1) {
        append_line(out, cap, &used, "S %d %s %d %lld\n", visible[index].id,
            type_name(visible[index].kind), visible[index].level,
            structure_output(colony, &visible[index]));
    }
    append_line(out, cap, &used, "END");
}
