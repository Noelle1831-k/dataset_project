#include "common.h"

static const char *sort_mode = "id";
static int sort_desc = 0;

static int compare_rows(const void *left, const void *right)
{
    const Quest *a = (const Quest *)left;
    const Quest *b = (const Quest *)right;
    int by_id = strcmp(a->id, b->id);
    if (strcmp(sort_mode, "id") == 0) {
        return sort_desc ? -by_id : by_id;
    }
    int av = strcmp(sort_mode, "score") == 0 ? dom_score(a) : a->enemy;
    int bv = strcmp(sort_mode, "score") == 0 ? dom_score(b) : b->enemy;
    if (av != bv) {
        return sort_desc ? bv - av : av - bv;
    }
    return by_id;
}

static int compare_hardest(const void *left, const void *right)
{
    const Quest *a = (const Quest *)left;
    const Quest *b = (const Quest *)right;
    int as = dom_score(a);
    int bs = dom_score(b);
    if (as != bs) {
        return bs - as;
    }
    return strcmp(a->id, b->id);
}

static StatusCode bounded(const Command *command, const char *name,
                          int low, int high, bool *present, int *value)
{
    const Field *field = cmd_field(command, name);
    if (field == NULL) {
        *present = false;
        return ST_OK;
    }
    int64_t parsed = 0;
    if (!lex_parse_int(field->value, &parsed)) {
        return ST_BAD_ARG;
    }
    if (parsed < low || parsed > high) {
        return ST_RANGE;
    }
    *present = true;
    *value = (int)parsed;
    return ST_OK;
}

static StatusCode matches(const Quest *quest, const Command *command, bool *result)
{
    const Field *id_field = cmd_field(command, "id");
    if (id_field != NULL && strcmp(quest->id, id_field->value) != 0) {
        *result = false;
        return ST_OK;
    }
    bool present = false;
    int value = 0;
    StatusCode status = bounded(command, "tier", 1, 5, &present, &value);
    if (status != ST_OK) {
        return status;
    }
    if (present && quest->tier != value) {
        *result = false;
        return ST_OK;
    }
    bool has_min = false;
    bool has_max = false;
    int minimum = 0;
    int maximum = 0;
    status = bounded(command, "min", 0, 10000, &has_min, &minimum);
    if (status != ST_OK) {
        return status;
    }
    status = bounded(command, "max", 0, 10000, &has_max, &maximum);
    if (status != ST_OK) {
        return status;
    }
    int score = dom_score(quest);
    if (has_min && score < minimum) {
        *result = false;
        return ST_OK;
    }
    if (has_max && score > maximum) {
        *result = false;
        return ST_OK;
    }
    *result = true;
    return ST_OK;
}

StatusCode srch_filter(Registry *registry, const Command *command,
                       Quest *output, int *out_count)
{
    const Field *sort_field = cmd_field(command, "sort");
    const Field *order_field = cmd_field(command, "order");
    const char *mode = sort_field == NULL ? "id" : sort_field->value;
    const char *order = order_field == NULL ? "asc" : order_field->value;
    if ((strcmp(mode, "id") != 0 && strcmp(mode, "score") != 0 &&
         strcmp(mode, "enemy") != 0) ||
        (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0)) {
        return ST_BAD_ARG;
    }
    int count = reg_count(registry);
    Quest *items = reg_items(registry);
    for (int i = 0; i < count; ++i) {
        output[i] = items[i];
    }
    int kept = 0;
    for (int i = 0; i < count; ++i) {
        bool keep = false;
        StatusCode status = matches(&output[i], command, &keep);
        if (status != ST_OK) {
            return status;
        }
        if (keep) {
            output[kept++] = output[i];
        }
    }
    sort_mode = mode;
    sort_desc = strcmp(order, "desc") == 0;
    qsort(output, (size_t)kept, sizeof(Quest), compare_rows);
    bool has_top = false;
    int top = 0;
    StatusCode status = bounded(command, "top", 1, 100, &has_top, &top);
    if (status != ST_OK) {
        return status;
    }
    if (has_top && kept > top) {
        kept = top;
    }
    *out_count = kept;
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *registry, int k,
                            Quest *output, int *out_count)
{
    int count = reg_count(registry);
    Quest *items = reg_items(registry);
    for (int i = 0; i < count; ++i) {
        output[i] = items[i];
    }
    qsort(output, (size_t)count, sizeof(Quest), compare_hardest);
    if (count > k) {
        count = k;
    }
    *out_count = count;
    return ST_OK;
}
