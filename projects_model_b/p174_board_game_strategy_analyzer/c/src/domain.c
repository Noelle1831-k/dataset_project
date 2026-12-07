#include "common.h"
static const char *ARCHETYPES[] = {"AGGRO", "CONTROL", "ECON", "TEMPO"};
static int is_archetype(const char *text) {
    int i;
    for (i = 0; i < 4; ++i) if (strcmp(text, ARCHETYPES[i]) == 0) return 1;
    return 0;
}
int dom_rate(int64_t games, int64_t wins, int64_t *rate) {
    if (games < 0 || wins < 0 || wins > games) return ST_DOMAIN;
    *rate = games == 0 ? 0 : (wins * 10000) / games;
    return ST_OK;
}
int dom_normalize(const char *text, char *out) {
    snprintf(out, 16, "%s", text);
    text_upper(out);
    return is_archetype(out) ? ST_OK : ST_DOMAIN;
}
int dom_make(const char *id, const char *name, const char *archetype, int64_t games,
             int64_t wins, Strategy *out) {
    if (id[0] == '\0' || name[0] == '\0') return ST_BAD_ARG;
    if (!is_archetype(archetype)) return ST_DOMAIN;
    if (games < 0 || wins < 0 || wins > games) return ST_DOMAIN;
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->name, sizeof(out->name), "%s", name);
    snprintf(out->archetype, sizeof(out->archetype), "%s", archetype);
    out->games = games;
    out->wins = wins;
    return dom_rate(games, wins, &out->rate);
}
int dom_delta(int64_t games, int64_t wins, int64_t dg, int64_t dw, int64_t *ng, int64_t *nw) {
    *ng = games + dg;
    *nw = wins + dw;
    if (*ng < 0 || *nw < 0 || *nw > *ng) return ST_DOMAIN;
    return ST_OK;
}
void dom_row(const Strategy *item, char *out, size_t size) {
    snprintf(out, size, "%s name=%s archetype=%s games=%" PRId64 " wins=%" PRId64 " rate=%" PRId64,
             item->id, item->name, item->archetype, item->games, item->wins, item->rate);
}
