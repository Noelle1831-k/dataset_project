#include "common.h"

static int rank_compare(const Unit *left, const Unit *right)
{
    if (left->power != right->power) {
        return left->power > right->power ? -1 : 1;
    }
    if (left->supply != right->supply) {
        return left->supply > right->supply ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static void sort_numbers(int64_t *values, int count)
{
    for (int i = 1; i < count; i++) {
        int64_t value = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > value) {
            values[j + 1] = values[j];
            j--;
        }
        values[j + 1] = value;
    }
}

int64_t met_median(int64_t *values, int count)
{
    int middle;
    if (count <= 0) {
        return 0;
    }
    sort_numbers(values, count);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_percentile90(int64_t *values, int count)
{
    if (count <= 0) {
        return 0;
    }
    sort_numbers(values, count);
    return values[(9 * count) / 10];
}

void met_analyze(const Unit *units, int count, Aggregate *result)
{
    int64_t powers[MAX_UNITS];
    memset(result, 0, sizeof(*result));
    result->units = count;
    for (int i = 0; i < count; i++) {
        powers[i] = units[i].power;
        result->total_power += units[i].power;
        if (units[i].status == US_ACTIVE) {
            result->active++;
            if (units[i].x >= 50) {
                result->control++;
            }
        } else {
            result->routed++;
        }
    }
    if (count > 0) {
        result->mean_power = result->total_power / count;
    }
    result->median_power = met_median(powers, count);
    result->p90_power = met_percentile90(powers, count);
}

static void advice_line(const Unit *unit, const Unit *units, int count,
                        char *buf, size_t cap)
{
    const Unit *best = NULL;
    int64_t best_distance = 0;
    if (unit->status == US_ROUTED) {
        snprintf(buf, cap, "ADVICE unit=%s action=RECOVER need=25", unit->id);
        return;
    }
    if (unit->supply < 20) {
        snprintf(buf, cap, "ADVICE unit=%s action=RESUPPLY need=20", unit->id);
        return;
    }
    for (int i = 0; i < count; i++) {
        const Unit *other = &units[i];
        int64_t dx, dy, distance;
        if (other->faction == unit->faction || other->status != US_ACTIVE) {
            continue;
        }
        dx = unit->x >= other->x ? unit->x - other->x : other->x - unit->x;
        dy = unit->y >= other->y ? unit->y - other->y : other->y - unit->y;
        distance = dx + dy;
        if (best == NULL || distance < best_distance ||
            (distance == best_distance && other->power > best->power) ||
            (distance == best_distance && other->power == best->power &&
             strcmp(other->id, best->id) < 0)) {
            best = other;
            best_distance = distance;
        }
    }
    if (best != NULL) {
        snprintf(buf, cap,
                 "ADVICE unit=%s action=ENGAGE target=%s distance=%" PRId64,
                 unit->id, best->id, best_distance);
        return;
    }
    {
        int64_t dx = unit->x < 50 ? 1 : unit->x > 50 ? -1 : 0;
        int64_t dy = unit->y < 50 ? 1 : unit->y > 50 ? -1 : 0;
        if (dx == 0 && dy == 0) {
            snprintf(buf, cap, "ADVICE unit=%s action=HOLD", unit->id);
        } else {
            snprintf(buf, cap,
                     "ADVICE unit=%s action=ADVANCE dx=%" PRId64
                     " dy=%" PRId64, unit->id, dx, dy);
        }
    }
}

StatusCode met_report(const Registry *reg, const LexLine *line,
                      char *out, size_t cap, char *err)
{
    const char *faction_text = lex_get(line, "faction");
    const char *focus_text = lex_get(line, "focus");
    const Unit *focus = NULL;
    Unit scope[MAX_UNITS];
    Unit ranked[MAX_UNITS];
    const Unit *all_units = reg_units(reg);
    int all_count = reg_count(reg);
    int count = 0;
    int rank_count;
    Aggregate data;
    char text[512];
    if (faction_text == NULL) {
        faction_text = "ANY";
    }
    if (!lex_token_ok(faction_text) ||
        (strcmp(faction_text, "A") != 0 && strcmp(faction_text, "B") != 0 &&
         strcmp(faction_text, "ANY") != 0)) {
        lex_fail(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (focus_text != NULL) {
        char focus_id[ID_LEN];
        if (lex_required_id(line, "focus", focus_id, sizeof(focus_id), err)
                != ST_OK) {
            return ST_BAD_ARG;
        }
        focus = reg_find_const(reg, focus_id);
        if (focus == NULL) {
            lex_fail(err, "NOT_FOUND");
            return ST_BAD_ARG;
        }
    }
    for (int i = 0; i < all_count; i++) {
        if (strcmp(faction_text, "ANY") == 0 ||
            all_units[i].faction == faction_text[0]) {
            scope[count] = all_units[i];
            count++;
        }
    }
    met_analyze(scope, count, &data);
    snprintf(text, sizeof(text),
             "REPORT faction=%s units=%" PRId64 " active=%" PRId64
             " routed=%" PRId64 " total_power=%" PRId64
             " mean_power=%" PRId64 " median_power=%" PRId64
             " p90_power=%" PRId64 " control=%" PRId64,
             faction_text, data.units, data.active, data.routed,
             data.total_power, data.mean_power, data.median_power,
             data.p90_power, data.control);
    if (out_append(out, cap, text) != 0) {
        lex_fail(err, "INTERNAL");
        return ST_BAD_ARG;
    }
    memcpy(ranked, scope, sizeof(Unit) * (size_t)count);
    for (int i = 1; i < count; i++) {
        Unit value = ranked[i];
        int j = i - 1;
        while (j >= 0 && rank_compare(&ranked[j], &value) > 0) {
            ranked[j + 1] = ranked[j];
            j--;
        }
        ranked[j + 1] = value;
    }
    rank_count = count < 3 ? count : 3;
    for (int i = 0; i < rank_count; i++) {
        char rank_text[256];
        snprintf(rank_text, sizeof(rank_text),
                 "RANK n=%d id=%s power=%" PRId64,
                 i + 1, ranked[i].id, ranked[i].power);
        if (out_append(out, cap, "\n") != 0 ||
            out_append(out, cap, rank_text) != 0) {
            lex_fail(err, "INTERNAL");
            return ST_BAD_ARG;
        }
    }
    if (focus != NULL) {
        char advice[256];
        advice_line(focus, all_units, all_count, advice, sizeof(advice));
        if (out_append(out, cap, "\n") != 0 ||
            out_append(out, cap, advice) != 0) {
            lex_fail(err, "INTERNAL");
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
