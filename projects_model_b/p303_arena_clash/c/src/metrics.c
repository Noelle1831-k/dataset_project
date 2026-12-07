#include "common.h"

static void met_sort_ints(int *values, size_t count)
{
    size_t i;

    for (i = 1; i < count; i++) {
        int moving = values[i];
        size_t j = i;
        while (j > 0 && moving < values[j - 1]) {
            values[j] = values[j - 1];
            j--;
        }
        values[j] = moving;
    }
}

void met_summarize(const Registry *registry, int *mean_hp, int *median_hp,
                   int *top_score)
{
    int active_hp[AD_MAX_PLAYERS];
    size_t active_count = 0;
    size_t i;
    long long total = 0;

    *mean_hp = 0;
    *median_hp = 0;
    *top_score = 0;
    for (i = 0; i < registry->count; i++) {
        const DomPlayer *player = &registry->players[i];
        int score = dom_score(player);
        if (score > *top_score) {
            *top_score = score;
        }
        if (player->status == DOM_ACTIVE) {
            active_hp[active_count] = player->hp;
            active_count++;
        }
    }
    if (active_count == 0) {
        return;
    }
    for (i = 0; i < active_count; i++) {
        total += active_hp[i];
    }
    *mean_hp = (int)(total / (long long)active_count);
    met_sort_ints(active_hp, active_count);
    if (active_count % 2 == 1) {
        *median_hp = active_hp[active_count / 2];
    } else {
        *median_hp = (active_hp[active_count / 2 - 1] +
                      active_hp[active_count / 2]) / 2;
    }
}

void met_render_stats(const Engine *engine, FILE *out)
{
    int mean_hp;
    int median_hp;
    int top_score;

    met_summarize(&engine->registry, &mean_hp, &median_hp, &top_score);
    fprintf(out,
            "STATS roster=%zu active=%zu down=%zu mean_hp=%d median_hp=%d "
            "top_score=%d registered=%d removed=%d strikes=%d damage=%d "
            "kos=%d journal=%zu\n",
            engine->registry.count,
            reg_active_count(&engine->registry),
            reg_down_count(&engine->registry), mean_hp, median_hp, top_score,
            engine->counters.total_registered,
            engine->counters.total_removed,
            engine->counters.total_strikes,
            engine->counters.total_damage,
            engine->counters.knockouts,
            jrn_history_size(&engine->journal));
}

void met_render_rank(const DomPlayer *players, size_t count, const char *mode,
                     FILE *out)
{
    size_t i;

    fprintf(out, "RANK count=%zu sort=%s\n", count, mode);
    for (i = 0; i < count; i++) {
        const DomPlayer *player = &players[i];
        fprintf(out,
                "#%zu id=%s score=%d wins=%d damage=%d hp=%d status=%s\n",
                i + 1, player->pid, dom_score(player), player->wins,
                player->damage, player->hp,
                dom_status_label(player->status));
    }
}
