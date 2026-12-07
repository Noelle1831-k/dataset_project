#include "common.h"

static Frame build_frame(const OperationEngine *engine) {
    Frame frame;
    frame.state = engine->state;
    frame.next_id = engine->registry.next_id;
    frame.row_count = engine->registry.count;
    for (int index = 0; index < engine->registry.count; index++) {
        frame.rows[index] = engine->registry.items[index];
    }
    return frame;
}

static void commit(OperationEngine *engine) {
    Frame frame = build_frame(engine);
    (void)jrn_capture(&engine->journal, &frame);
}

static void restore(OperationEngine *engine, const Frame *frame) {
    engine->state = frame->state;
    engine->registry.count = frame->row_count;
    engine->registry.next_id = frame->next_id;
    for (int index = 0; index < frame->row_count; index++) {
        engine->registry.items[index] = frame->rows[index];
    }
}

StatusCode ops_initialize(OperationEngine *engine, int width, int shields) {
    GameState fresh = {width, 1, 0, 0, width / 2, shields, true, false};
    engine->state = fresh;
    reg_reset(&engine->registry);
    Frame frame = build_frame(engine);
    jrn_reset(&engine->journal, &frame);
    printf("OK INIT width=%d shields=%d wave=1 tick=0\n", width, shields);
    return ST_OK;
}

StatusCode ops_spawn(OperationEngine *engine, AlienKind kind, int x, int hp) {
    if (!engine->state.initialized) return ST_STATE;
    if (x >= engine->state.width) return ST_RANGE;
    if (engine->registry.count >= MAX_ALIENS) return ST_LIMIT;
    Alien alien = dom_build_alien(engine->registry.next_id, kind, x, hp);
    reg_add(&engine->registry, &alien);
    commit(engine);
    char kind_name[16];
    dom_kind_name(alien.kind, kind_name, sizeof(kind_name));
    printf("OK SPAWN id=%d kind=%s x=%d hp=%d points=%d\n",
           alien.aid, kind_name, alien.x, alien.hp, alien.points);
    return ST_OK;
}

StatusCode ops_move(OperationEngine *engine, int delta) {
    if (!engine->state.initialized) return ST_STATE;
    int target = engine->state.ship_x + delta;
    if (target < 0 || target >= engine->state.width) return ST_BOUNDS;
    engine->state.ship_x = target;
    commit(engine);
    printf("OK MOVE x=%d\n", target);
    return ST_OK;
}

StatusCode ops_fire(OperationEngine *engine, int aid) {
    if (!engine->state.initialized) return ST_STATE;
    Alien *alien = reg_get(&engine->registry, aid);
    if (alien == NULL) return ST_NOT_FOUND;
    if (!alien->alive) return ST_DEAD;
    bool destroyed = dom_damage(alien, 1);
    if (destroyed) engine->state.score += alien->points;
    commit(engine);
    printf("OK FIRE id=%d hp=%d destroyed=%d score=%d\n",
           aid, alien->hp, destroyed ? 1 : 0, engine->state.score);
    return ST_OK;
}

StatusCode ops_step(OperationEngine *engine, int count) {
    if (!engine->state.initialized) return ST_STATE;
    for (int pass = 0; pass < count; pass++) {
        engine->state.tick++;
        for (int index = 0; index < engine->registry.count; index++) {
            Alien *alien = &engine->registry.items[index];
            if (!alien->alive) continue;
            if (engine->state.tick % dom_kind_speed(alien->kind) != 0) continue;
            int direction = ((alien->aid + engine->state.tick) % 2 == 0) ? 1 : -1;
            int target = alien->x + direction;
            if (target < 0 || target >= engine->state.width) {
                target = alien->x - direction;
            }
            alien->x = target;
        }
    }
    commit(engine);
    printf("OK STEP n=%d tick=%d alive=%d\n", count, engine->state.tick,
           reg_alive_count(&engine->registry));
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, int steps) {
    if (!engine->state.initialized) return ST_STATE;
    Frame restored;
    if (!jrn_rollback(&engine->journal, steps, &restored)) return ST_EMPTY;
    restore(engine, &restored);
    printf("OK ROLLBACK steps=%d tick=%d score=%d\n", steps,
           engine->state.tick, engine->state.score);
    return ST_OK;
}

StatusCode ops_report(OperationEngine *engine, const char *view,
                      const char *kind, int limit) {
    if (!engine->state.initialized) return ST_STATE;
    Alien rows[MAX_ALIENS];
    int count = 0;
    reg_sorted(&engine->registry, rows, &count);
    if (strcmp(view, "state") == 0) {
        char line[512];
        dom_state_header(&engine->state, reg_alive_count(&engine->registry),
                         count, line, sizeof(line));
        printf("%s\n", line);
        return ST_OK;
    }
    if (strcmp(view, "roster") == 0) {
        Alien chosen[MAX_ALIENS];
        int chosen_count = 0;
        srch_filter(rows, count, kind, chosen, &chosen_count);
        char line[512];
        for (int index = 0; index < chosen_count; index++) {
            dom_alien_line(&chosen[index], line, sizeof(line));
            printf("%s\n", line);
        }
        printf("END ROSTER count=%d\n", chosen_count);
        return ST_OK;
    }
    if (strcmp(view, "stats") == 0) {
        char line[512];
        met_describe(rows, count, &engine->registry, line, sizeof(line));
        printf("%s\n", line);
        return ST_OK;
    }
    if (strcmp(view, "top") == 0) {
        Alien best[MAX_ALIENS];
        int best_count = 0;
        srch_top(rows, count, limit, best, &best_count);
        char kind_name[16];
        for (int index = 0; index < best_count; index++) {
            dom_kind_name(best[index].kind, kind_name, sizeof(kind_name));
            printf("TOP rank=%d id=%d points=%d kind=%s\n", index + 1,
                   best[index].aid, best[index].points, kind_name);
        }
        printf("END TOP count=%d\n", best_count);
        return ST_OK;
    }
    return ST_BAD_ARG;
}
