#include "common.h"

static const char *const REPORT_KEYS[] = {"id"};

static int compare_i64(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

int64_t met_median(int64_t *values, size_t count)
{
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(int64_t), compare_i64);
    return values[(count - 1) / 2];
}

void met_report(OperationEngine *engine, const Parsed *parsed, Response *response)
{
    Unit ordered[MAX_UNITS];
    int64_t powers[MAX_UNITS];
    size_t count;
    size_t index;
    int64_t total = 0;
    int64_t claimed = 0;
    int64_t maximum = 0;
    int64_t average = 0;

    if (!engine->world.ready) {
        res_error(response, "INIT");
        return;
    }
    if (parsed->arg_count != 0) {
        res_error(response, "ARG");
        return;
    }
    count = reg_ordered(&engine->registry, ordered);
    for (index = 0; index < count; ++index) {
        powers[index] = ordered[index].power;
        total += ordered[index].power;
        if (ordered[index].claimed != 0) {
            claimed += 1;
        }
        if (ordered[index].power > maximum) {
            maximum = ordered[index].power;
        }
    }
    if (count > 0) {
        average = total / (int64_t)count;
    }
    res_add(response,
            "REPORT tick=%" PRId64 " units=%zu claimed=%" PRId64
            " energy=%" PRId64 " avg=%" PRId64 " median=%" PRId64
            " max=%" PRId64,
            engine->world.tick, count, claimed, engine->world.energy,
            average, met_median(powers, count), maximum);
}

void met_unit_report(OperationEngine *engine, const Parsed *parsed,
                     Response *response)
{
    char uid[ID_CAP];
    const Unit *unit;

    if (lex_check_allowed(parsed, REPORT_KEYS, 1) != NULL) {
        res_error(response, "ARG");
        return;
    }
    if (!lex_parse_word(lex_get(parsed, "id"), uid, sizeof(uid))) {
        res_error(response, "ARG");
        return;
    }
    unit = reg_get_const(&engine->registry, uid);
    if (unit == NULL) {
        res_error(response, "NOTFOUND");
        return;
    }
    res_add(response,
            "REPORT %s team=%s r=%" PRId64 " c=%" PRId64 " power=%" PRId64
            " cost=%" PRId64 " moves=%" PRId64 " claimed=%" PRId64
            " score=%" PRId64,
            unit->uid, unit->team, unit->r, unit->c, unit->power, unit->cost,
            unit->moves, unit->claimed, dom_score(unit, &engine->world));
}
