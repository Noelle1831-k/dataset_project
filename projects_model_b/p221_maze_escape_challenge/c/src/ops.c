#include "common.h"

static Run *ops_lookup(Registry *registry, int run_id) {
    return reg_find(registry, run_id);
}

StatusCode ops_init(Registry *registry, Journal *journal, int level, int budget,
                    char *out, size_t cap) {
    Run *run;
    (void)journal;
    run = reg_create(registry, level, budget);
    if (run == NULL) {
        return ST_STATE;
    }
    snprintf(out, cap, "OK INIT run=R%d level=%d budget=%d size=%dx%d start=0,0 exit=%d,%d",
             run->run_id, run->level, run->budget, run->height, run->width,
             run->height - 1, run->width - 1);
    return ST_OK;
}

StatusCode ops_move(Registry *registry, Journal *journal, int run_id,
                    const char *direction, char *out, size_t cap) {
    Run *run = ops_lookup(registry, run_id);
    int row;
    int col;
    int cost = 1;
    const char *tile;
    size_t used;
    if (run == NULL) {
        return ST_NOT_FOUND;
    }
    if (strcmp(run->status, "ACTIVE") != 0) {
        return ST_STATE;
    }
    row = run->pos_r;
    col = run->pos_c;
    if (direction[0] == 'N') {
        row -= 1;
    } else if (direction[0] == 'E') {
        col += 1;
    } else if (direction[0] == 'S') {
        row += 1;
    } else {
        col -= 1;
    }
    if (!dom_in_bounds(run, row, col)) {
        return ST_BOUNDS;
    }
    tile = dom_tile_type(run, row, col);
    if (strcmp(tile, "WALL") == 0) {
        return ST_WALL;
    }
    {
        Saved saved;
        dom_snapshot(run, &saved);
        jrn_record(journal, run_id, &saved);
    }
    run->pos_r = row;
    run->pos_c = col;
    run->steps += 1;
    if (strcmp(tile, "TRAP") == 0) {
        run->traps += 1;
        cost += 2;
    }
    run->energy = run->energy > cost ? run->energy - cost : 0;
    if (strcmp(tile, "EXIT") == 0) {
        snprintf(run->status, sizeof(run->status), "ESCAPED");
    } else if (run->energy == 0) {
        snprintf(run->status, sizeof(run->status), "EXHAUSTED");
    } else {
        snprintf(run->status, sizeof(run->status), "ACTIVE");
    }
    snprintf(out, cap, "OK MOVE run=R%d pos=%d,%d tile=%s steps=%d energy=%d status=%s",
             run->run_id, run->pos_r, run->pos_c, tile, run->steps, run->energy, run->status);
    if (strcmp(run->status, "ESCAPED") == 0) {
        used = strlen(out);
        snprintf(out + used, cap - used, " score=%" PRId64, met_score_run(run));
    }
    return ST_OK;
}

StatusCode ops_undo(Registry *registry, Journal *journal, int run_id, int count,
                    char *out, size_t cap) {
    Run *run = ops_lookup(registry, run_id);
    Saved replayed[100];
    int reverted;
    int index;
    if (run == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_can_revert(journal, run_id, count)) {
        return ST_EMPTY;
    }
    reverted = jrn_revert(journal, run_id, count, replayed, 100);
    for (index = 0; index < reverted; ++index) {
        dom_restore(run, &replayed[index]);
    }
    snprintf(out, cap, "OK UNDO run=R%d reverted=%d pos=%d,%d steps=%d energy=%d status=%s",
             run->run_id, reverted, run->pos_r, run->pos_c, run->steps, run->energy, run->status);
    return ST_OK;
}

StatusCode ops_inspect(Registry *registry, int run_id, int row, int col, bool has_cell,
                       char *out, size_t cap) {
    Run *run = ops_lookup(registry, run_id);
    if (run == NULL) {
        return ST_NOT_FOUND;
    }
    if (has_cell) {
        if (!dom_in_bounds(run, row, col)) {
            return ST_BOUNDS;
        }
        snprintf(out, cap, "OK INSPECT run=R%d cell=%d,%d type=%s",
                 run->run_id, row, col, dom_tile_type(run, row, col));
    } else {
        snprintf(out, cap,
                 "OK INSPECT run=R%d pos=%d,%d tile=%s steps=%d energy=%d traps=%d status=%s",
                 run->run_id, run->pos_r, run->pos_c,
                 dom_tile_type(run, run->pos_r, run->pos_c), run->steps, run->energy,
                 run->traps, run->status);
    }
    return ST_OK;
}

StatusCode ops_score(Registry *registry, int run_id, char *out, size_t cap) {
    Run *run = ops_lookup(registry, run_id);
    if (run == NULL) {
        return ST_NOT_FOUND;
    }
    snprintf(out, cap, "OK SCORE run=R%d value=%" PRId64 " status=%s steps=%d energy=%d traps=%d",
             run->run_id, met_score_run(run), run->status, run->steps, run->energy, run->traps);
    return ST_OK;
}

StatusCode ops_stats(Registry *registry, char *out, size_t cap) {
    const Run *runs[MAX_RUNS];
    int64_t steps[MAX_RUNS];
    int64_t scores[MAX_RUNS];
    Ranked ranked[3];
    char top[256];
    int count = registry->count;
    int active;
    int escaped;
    int exhausted;
    int index;
    int ranked_count;
    int64_t median_steps;
    int64_t p90_steps;
    int64_t average;
    int outliers;
    for (index = 0; index < count; ++index) {
        runs[index] = &registry->runs[index];
        steps[index] = runs[index]->steps;
        scores[index] = met_score_run(runs[index]);
    }
    reg_status_counts(registry, &active, &escaped, &exhausted);
    median_steps = met_median(steps, count);
    p90_steps = met_percentile(steps, count, 90);
    outliers = met_outliers(steps, count, median_steps);
    average = met_mean(scores, count);
    ranked_count = srch_rank(runs, count, 3, ranked);
    met_format_ranking(top, sizeof(top), ranked, ranked_count);
    snprintf(out, cap,
             "OK STATS runs=%d active=%d escaped=%d exhausted=%d avg_score=%" PRId64
             " median_steps=%" PRId64 " p90_steps=%" PRId64 " outliers=%d top=%s",
             count, active, escaped, exhausted, average, median_steps, p90_steps,
             outliers, top);
    return ST_OK;
}
