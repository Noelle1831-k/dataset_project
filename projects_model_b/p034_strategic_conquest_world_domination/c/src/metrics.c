#include "common.h"

static int cmp_value(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int64_t met_mean(const int64_t *values, int count)
{
    int index;
    int64_t total = 0;
    if (count <= 0) return 0;
    for (index = 0; index < count; ++index) total += values[index];
    return total / count;
}

int64_t met_median(const int64_t *values, int count)
{
    int64_t ordered[MAX_TERRITORIES];
    int index;
    int mid;
    if (count <= 0) return 0;
    for (index = 0; index < count; ++index) ordered[index] = values[index];
    qsort(ordered, (size_t)count, sizeof(int64_t), cmp_value);
    mid = count / 2;
    if (count % 2 == 1) return ordered[mid];
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

int64_t met_dominance_bp(int64_t owned, int64_t total)
{
    if (total <= 0) return 0;
    return owned * 10000 / total;
}

void met_render_territory(const Territory *territory, char *buf, size_t cap)
{
    snprintf(buf, cap,
             "OK INSPECT id=%s name=%s terrain=%s owner=%s troops=%" PRId64
             " fort=%" PRId64 " resource=%" PRId64 " power=%" PRId64,
             territory->tid, territory->name, territory->terrain, territory->owner,
             territory->troops, territory->fort, territory->resource,
             dom_power(territory));
}

void met_render_report(const GameState *state, char *buf, size_t cap)
{
    int64_t troops[MAX_TERRITORIES];
    char top_text[32];
    const Territory *top = NULL;
    int count = 0;
    int index;
    int64_t owned;
    int64_t total;
    for (index = 0; index < state->registry.count; ++index) {
        const Territory *territory = &state->registry.items[index];
        if (strcmp(territory->owner, "PLAYER") != 0) continue;
        troops[count++] = territory->troops;
        if (top == NULL || dom_power(territory) > dom_power(top)
            || (dom_power(territory) == dom_power(top)
                && strcmp(territory->tid, top->tid) < 0)) {
            top = territory;
        }
    }
    owned = count;
    total = state->registry.count;
    if (top == NULL) {
        snprintf(top_text, sizeof top_text, "-");
    } else {
        snprintf(top_text, sizeof top_text, "%s:%" PRId64, top->tid, dom_power(top));
    }
    snprintf(buf, cap,
             "OK REPORT faction=%s owned=%" PRId64 " total=%" PRId64
             " dominance_bp=%" PRId64 " gold=%" PRId64 " turn=%" PRId64
             " troops=%" PRId64 " income=%" PRId64 " mean_troops=%" PRId64
             " median_troops=%" PRId64 " top=%s",
             state->faction, owned, total, met_dominance_bp(owned, total),
             state->gold, state->turn, reg_total_troops(&state->registry),
             reg_income(&state->registry), met_mean(troops, count),
             met_median(troops, count), top_text);
}
