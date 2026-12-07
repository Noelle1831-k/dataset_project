#include "common.h"

typedef struct {
    int begin;
    int finish;
    char id[ID_CAP];
} Slot;

static bool is_status(const char *value)
{
    return strcmp(value, "pending") == 0 || strcmp(value, "active") == 0 ||
           strcmp(value, "done") == 0;
}

static bool numeric_key(const char *key)
{
    return strcmp(key, "pri") == 0 || strcmp(key, "dur") == 0 || strcmp(key, "start") == 0 ||
           strcmp(key, "progress") == 0;
}

static StatusCode decode_operand(const char *key, const char *raw, long long *number, char *text)
{
    long long low = 0;
    long long high = 0;
    StatusCode code = ST_OK;
    if (strcmp(key, "pri") == 0) {
        low = 0;
        high = 100;
    } else if (strcmp(key, "dur") == 0) {
        low = 1;
        high = 600;
    } else if (strcmp(key, "start") == 0) {
        low = 0;
        high = 10080;
    } else if (strcmp(key, "progress") == 0) {
        low = 0;
        high = 100;
    }
    if (numeric_key(key)) {
        return lex_integer(raw, low, high, number);
    }
    if (strcmp(key, "status") == 0) {
        if (!is_status(raw)) {
            return ST_BAD_ARG;
        }
    } else if (!lex_label(raw, 24)) {
        return ST_BAD_ARG;
    }
    snprintf(text, VAL_CAP, "%s", raw);
    return code;
}

static bool compare_number(long long left, long long right, const char *op)
{
    if (strcmp(op, "eq") == 0) {
        return left == right;
    }
    if (strcmp(op, "ne") == 0) {
        return left != right;
    }
    if (strcmp(op, "lt") == 0) {
        return left < right;
    }
    if (strcmp(op, "le") == 0) {
        return left <= right;
    }
    if (strcmp(op, "gt") == 0) {
        return left > right;
    }
    return left >= right;
}

static bool compare_text(const char *left, const char *right, const char *op)
{
    const int order = strcmp(left, right);
    if (strcmp(op, "eq") == 0) {
        return order == 0;
    }
    if (strcmp(op, "ne") == 0) {
        return order != 0;
    }
    if (strcmp(op, "lt") == 0) {
        return order < 0;
    }
    if (strcmp(op, "le") == 0) {
        return order <= 0;
    }
    if (strcmp(op, "gt") == 0) {
        return order > 0;
    }
    return order >= 0;
}

static bool field_matches(const Task *task, const char *key, const char *op, long long number,
                          const char *text)
{
    if (strcmp(key, "status") == 0) {
        return compare_text(dom_flow_name(dom_flow(task)), text, op);
    }
    if (strcmp(key, "tag") == 0) {
        return compare_text(task->tag, text, op);
    }
    if (strcmp(key, "title") == 0) {
        return compare_text(task->title, text, op);
    }
    if (strcmp(key, "pri") == 0) {
        return compare_number(task->pri, number, op);
    }
    if (strcmp(key, "dur") == 0) {
        return compare_number(task->dur, number, op);
    }
    if (strcmp(key, "start") == 0) {
        return compare_number(task->start, number, op);
    }
    return compare_number(task->progress, number, op);
}

StatusCode srch_filter(const Registry *reg, const PairMap *pairs)
{
    static const char *const KEYS[] = {"pri", "dur", "start", "progress", "status", "tag", "title"};
    static const char *const OPS[] = {"eq", "ne", "lt", "le", "gt", "ge"};
    const char *key = pair_get(pairs, "key");
    const char *op = pair_get(pairs, "op");
    const char *raw = pair_get(pairs, "val");
    long long number = 0;
    char text[VAL_CAP];
    Task rows[SCHED_CAP];
    int count = 0;
    int index = 0;
    int hits = 0;
    int k = 0;
    if (key == NULL || op == NULL || raw == NULL) {
        return ST_BAD_ARG;
    }
    for (k = 0; k < (int)(sizeof(KEYS) / sizeof(KEYS[0])); k += 1) {
        if (strcmp(key, KEYS[k]) == 0) {
            break;
        }
    }
    if (k >= (int)(sizeof(KEYS) / sizeof(KEYS[0]))) {
        return ST_BAD_ARG;
    }
    for (k = 0; k < (int)(sizeof(OPS) / sizeof(OPS[0])); k += 1) {
        if (strcmp(op, OPS[k]) == 0) {
            break;
        }
    }
    if (k >= (int)(sizeof(OPS) / sizeof(OPS[0]))) {
        return ST_BAD_ARG;
    }
    text[0] = '\0';
    if (decode_operand(key, raw, &number, text) != ST_OK) {
        return ST_BAD_ARG;
    }
    reg_ranked(reg, rows, &count);
    for (index = 0; index < count; index += 1) {
        if (field_matches(&rows[index], key, op, number, text)) {
            hits += 1;
        }
    }
    printf("FILTER %d\n", hits);
    for (index = 0; index < count; index += 1) {
        if (field_matches(&rows[index], key, op, number, text)) {
            printf("ROW %s %s %d %d\n", rows[index].id,
                   dom_flow_name(dom_flow(&rows[index])), rows[index].pri, rows[index].dur);
        }
    }
    return ST_OK;
}

static int slot_order(const void *left, const void *right)
{
    const Slot *first = (const Slot *)left;
    const Slot *second = (const Slot *)right;
    if (first->begin != second->begin) {
        return first->begin - second->begin;
    }
    {
        const int order = strcmp(first->id, second->id);
        if (order != 0) {
            return order;
        }
    }
    return first->finish - second->finish;
}

StatusCode srch_plan(const Registry *reg)
{
    Task ranked[SCHED_CAP];
    Slot slots[SCHED_CAP];
    int count = 0;
    int used = 0;
    int index = 0;
    int cursor = 0;
    long long planned = 0;
    long long rate = 0;
    reg_ranked(reg, ranked, &count);
    for (index = 0; index < count; index += 1) {
        if (dom_flow(&ranked[index]) == FLOW_DONE) {
            continue;
        }
        slots[used].begin = cursor > ranked[index].start ? cursor : ranked[index].start;
        slots[used].finish = slots[used].begin + ranked[index].dur;
        snprintf(slots[used].id, ID_CAP, "%s", ranked[index].id);
        cursor = slots[used].finish;
        planned += ranked[index].dur;
        used += 1;
    }
    if (used > 1) {
        qsort(slots, (size_t)used, sizeof(Slot), slot_order);
    }
    if (cursor > 0) {
        rate = planned * 10000 / cursor;
    }
    printf("PLAN %d %d %lld\n", used, cursor, rate);
    for (index = 0; index < used; index += 1) {
        printf("SLOT %s %d %d\n", slots[index].id, slots[index].begin, slots[index].finish);
    }
    return ST_OK;
}
