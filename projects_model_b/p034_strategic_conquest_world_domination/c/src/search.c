#include "common.h"

static const char *const TERRAIN_NAMES[] = {
    "PLAINS", "HILLS", "FOREST", "DESERT", "MOUNTAIN",
};
static const char *const OWNER_NAMES[] = {"PLAYER", "ENEMY", "NEUTRAL"};

static int cmp_power(const void *left, const void *right)
{
    const Territory *a = *(const Territory *const *)left;
    const Territory *b = *(const Territory *const *)right;
    int64_t power_a = dom_power(a);
    int64_t power_b = dom_power(b);
    if (power_a != power_b) return power_a > power_b ? -1 : 1;
    return strcmp(a->tid, b->tid);
}

void srch_filter(const Registry *registry, const Command *cmd, OpResult *out)
{
    const Territory *sorted[MAX_TERRITORIES];
    char code[32];
    char terrain[MAX_VAL];
    char owner[MAX_VAL];
    char body[512];
    char line[OUT_CAP];
    bool has_terrain = lex_has(cmd, "terrain");
    bool has_owner = lex_has(cmd, "owner");
    size_t used = 0;
    int count = 0;
    int total;
    int index;
    body[0] = '\0';
    if (has_terrain && !lex_token(cmd, "terrain", TERRAIN_NAMES, 5,
                                  terrain, sizeof terrain, code, sizeof code)) {
        op_set_err(out, code);
        return;
    }
    if (has_owner && !lex_token(cmd, "owner", OWNER_NAMES, 3,
                                owner, sizeof owner, code, sizeof code)) {
        op_set_err(out, code);
        return;
    }
    total = reg_sorted(registry, sorted);
    for (index = 0; index < total; ++index) {
        const Territory *territory = sorted[index];
        if (has_terrain && strcmp(territory->terrain, terrain) != 0) continue;
        if (has_owner && strcmp(territory->owner, owner) != 0) continue;
        if (count > 0 && used < sizeof body - 1) body[used++] = ',';
        snprintf(body + used, sizeof body - used, "%s", territory->tid);
        used += strlen(territory->tid);
        ++count;
    }
    if (count == 0) {
        op_set_ok(out, "OK FILTER count=0 ids=-");
        return;
    }
    snprintf(line, sizeof line, "OK FILTER count=%d ids=%s", count, body);
    op_set_ok(out, line);
}

void srch_leaderboard(const Registry *registry, const Command *cmd, OpResult *out)
{
    const Territory *sorted[MAX_TERRITORIES];
    char code[32];
    char body[512];
    char line[OUT_CAP];
    int64_t k = 0;
    int total;
    int limit;
    int index;
    size_t used = 0;
    if (!lex_int(cmd, "k", 1, 12, &k, code, sizeof code)) {
        op_set_err(out, code);
        return;
    }
    total = reg_sorted(registry, sorted);
    qsort(sorted, (size_t)total, sizeof(Territory *), cmp_power);
    limit = (int)k < total ? (int)k : total;
    body[0] = '\0';
    for (index = 0; index < limit; ++index) {
        if (index > 0) body[used++] = ',';
        snprintf(body + used, sizeof body - used, "%s:%" PRId64,
                 sorted[index]->tid, dom_power(sorted[index]));
        used = strlen(body);
    }
    snprintf(line, sizeof line, "OK LEADERBOARD k=%" PRId64 " entries=%s", k, body);
    op_set_ok(out, line);
}
