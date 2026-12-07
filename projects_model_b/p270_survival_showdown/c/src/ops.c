#include "common.h"

static void ops_capture(Engine *engine, Snapshot *state) {
    state->player = engine->player;
    state->enemy_count = reg_snapshot(&engine->registry, state->enemies);
    state->score = engine->score;
    state->kills = engine->kills;
    state->tick = engine->tick;
}

static void ops_restore(Engine *engine, const Snapshot *state) {
    engine->player = state->player;
    reg_restore(&engine->registry, state->enemies, state->enemy_count);
    engine->score = state->score;
    engine->kills = state->kills;
    engine->tick = state->tick;
}

static void ops_record(Engine *engine) {
    Snapshot state;
    ops_capture(engine, &state);
    jrn_record(&engine->journal, &state);
}

static bool read_int(const Lexed *lexed, const char *key, int64_t low,
                     int64_t high, int64_t *out) {
    return lex_int(lex_get(lexed, key), low, high, out);
}

static void ops_init(Engine *engine, const Lexed *lexed) {
    if (engine->initialized) {
        printf("ERR STATE\n");
        return;
    }
    const char *required[] = {"hp", "ammo", "armor", "sector", "wave"};
    if (lex_keys(lexed, required, 5, NULL, 0) != NULL) {
        printf("ERR BAD_ARG\n");
        return;
    }
    int64_t hp = 0;
    int64_t ammo = 0;
    int64_t armor = 0;
    int64_t sector = 0;
    int64_t wave = 0;
    bool ok = read_int(lexed, "hp", 1, HP_CAP, &hp);
    ok = ok && read_int(lexed, "ammo", 0, AMMO_CAP, &ammo);
    ok = ok && read_int(lexed, "armor", 0, ARMOR_CAP, &armor);
    ok = ok && read_int(lexed, "sector", 0, MAX_SECTOR, &sector);
    ok = ok && read_int(lexed, "wave", 1, 9, &wave);
    if (!ok) {
        printf("ERR BAD_ARG\n");
        return;
    }
    engine->player = dom_build_player((int)hp, (int)ammo, (int)armor,
                                      (int)sector, (int)wave);
    reg_clear(&engine->registry);
    jrn_reset(&engine->journal);
    engine->score = 0;
    engine->kills = 0;
    engine->tick = 0;
    engine->initialized = true;
    ops_record(engine);
    printf("OK INIT hp=%d ammo=%d armor=%d sector=%d wave=%d\n",
           engine->player.hp, engine->player.ammo, engine->player.armor,
           engine->player.sector, engine->player.base_wave);
}

static void ops_spawn(Engine *engine, const Lexed *lexed) {
    const char *required[] = {"id", "kind", "hp", "threat", "sector"};
    if (lex_keys(lexed, required, 5, NULL, 0) != NULL) {
        printf("ERR BAD_ARG\n");
        return;
    }
    const char *ident = lex_get(lexed, "id");
    const char *kind = lex_get(lexed, "kind");
    int64_t hp = 0;
    int64_t threat = 0;
    int64_t sector = 0;
    if (!lex_ident(ident) || !dom_kind_ok(kind) ||
        !read_int(lexed, "hp", 1, HP_CAP, &hp) ||
        !read_int(lexed, "threat", 1, 20, &threat) ||
        !read_int(lexed, "sector", 0, MAX_SECTOR, &sector)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    engine->tick++;
    Enemy enemy = dom_build_enemy(ident, kind, (int)hp, (int)threat,
                                  (int)sector, engine->tick);
    const char *code = reg_add(&engine->registry, &enemy);
    if (code != NULL) {
        engine->tick--;
        printf("ERR %s\n", code);
        return;
    }
    ops_record(engine);
    printf("OK SPAWN id=%s kind=%s hp=%d threat=%d sector=%d active=%d\n",
           enemy.ident, enemy.kind, enemy.hp, enemy.threat, enemy.sector,
           reg_active(&engine->registry));
}

static void ops_engage(Engine *engine, const Lexed *lexed) {
    const char *required[] = {"id", "weapon", "power"};
    if (lex_keys(lexed, required, 3, NULL, 0) != NULL) {
        printf("ERR BAD_ARG\n");
        return;
    }
    const char *ident = lex_get(lexed, "id");
    const char *weapon = lex_get(lexed, "weapon");
    int64_t power = 0;
    if (!lex_ident(ident) || !dom_weapon_ok(weapon) ||
        !read_int(lexed, "power", 1, 9, &power)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Enemy *enemy = reg_get(&engine->registry, ident);
    if (enemy == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (!dom_alive(&engine->player)) {
        printf("ERR STATE\n");
        return;
    }
    if (!enemy->active) {
        printf("ERR INACTIVE\n");
        return;
    }
    const Weapon *spec = dom_weapon(weapon);
    int distance = engine->player.sector - enemy->sector;
    if (distance < 0) {
        distance = -distance;
    }
    if (distance > spec->reach) {
        printf("ERR RANGE\n");
        return;
    }
    if (engine->player.ammo < spec->cost) {
        printf("ERR AMMO\n");
        return;
    }
    engine->player.ammo -= spec->cost;
    int damage = (int)power * spec->multiplier;
    enemy->hp = enemy->hp - damage;
    if (enemy->hp < 0) {
        enemy->hp = 0;
    }
    bool killed = enemy->hp <= 0;
    int retaliation = 0;
    if (killed) {
        enemy->active = false;
        engine->kills++;
        int wave = dom_current_wave(&engine->player, engine->kills);
        int64_t gain = (20 + 2 * enemy->max_hp + 3 * enemy->threat +
                        4 * (int)power) * (int64_t)wave;
        engine->score += gain;
    } else {
        int raw = enemy->threat * 2;
        retaliation = raw - engine->player.armor / 10;
        if (retaliation < 0) {
            retaliation = 0;
        }
        engine->player.hp -= retaliation;
        if (engine->player.hp < 0) {
            engine->player.hp = 0;
        }
        if (raw > 0 && engine->player.armor > 0) {
            engine->player.armor--;
        }
    }
    engine->tick++;
    ops_record(engine);
    printf("OK ENGAGE id=%s damage=%d killed=%d hp_left=%d score=%" PRId64
           " hp=%d ammo=%d wave=%d retaliation=%d\n",
           enemy->ident, damage, killed ? 1 : 0, enemy->hp, engine->score,
           engine->player.hp, engine->player.ammo,
           dom_current_wave(&engine->player, engine->kills), retaliation);
}

static void ops_supply(Engine *engine, const Lexed *lexed) {
    const char *required[] = {"kind", "amount"};
    if (lex_keys(lexed, required, 2, NULL, 0) != NULL) {
        printf("ERR BAD_ARG\n");
        return;
    }
    const char *kind = lex_get(lexed, "kind");
    int64_t amount = 0;
    if (!dom_supply_ok(kind) || !read_int(lexed, "amount", 1, 50, &amount)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!dom_alive(&engine->player)) {
        printf("ERR STATE\n");
        return;
    }
    int cap = 0;
    const char *field = dom_supply_field(kind, &cap);
    int *slot = NULL;
    if (strcmp(field, "hp") == 0) {
        slot = &engine->player.hp;
    } else if (strcmp(field, "ammo") == 0) {
        slot = &engine->player.ammo;
    } else {
        slot = &engine->player.armor;
    }
    if (*slot + (int)amount > cap) {
        printf("ERR CAP\n");
        return;
    }
    int64_t cost = (int64_t)dom_supply_price(kind) * amount;
    if (engine->score < cost) {
        printf("ERR SCORE\n");
        return;
    }
    engine->score -= cost;
    *slot += (int)amount;
    engine->tick++;
    ops_record(engine);
    printf("OK SUPPLY kind=%s amount=%" PRId64 " hp=%d ammo=%d armor=%d "
           "score=%" PRId64 "\n",
           kind, amount, engine->player.hp, engine->player.ammo,
           engine->player.armor, engine->score);
}

static void ops_rollback(Engine *engine, const Lexed *lexed) {
    const char *required[] = {"steps"};
    if (lex_keys(lexed, required, 1, NULL, 0) != NULL) {
        printf("ERR BAD_ARG\n");
        return;
    }
    int64_t steps = 0;
    if (!read_int(lexed, "steps", 1, 10, &steps)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Snapshot state;
    if (!jrn_rollback(&engine->journal, (int)steps, &state)) {
        printf("ERR RANGE\n");
        return;
    }
    ops_restore(engine, &state);
    printf("OK ROLLBACK steps=%" PRId64 " tick=%d score=%" PRId64
           " hp=%d kills=%d\n",
           steps, engine->tick, engine->score, engine->player.hp, engine->kills);
}

static void ops_report(Engine *engine, const Lexed *lexed) {
    const char *mode = lex_get(lexed, "mode");
    char buffer[SEARCH_LINE_MAX];
    if (mode != NULL && strcmp(mode, "state") == 0) {
        const char *mode_only[] = {"mode"};
        if (lex_keys(lexed, mode_only, 1, NULL, 0) != NULL) {
            printf("ERR BAD_ARG\n");
            return;
        }
        met_state(buffer, sizeof(buffer), &engine->player, engine->score,
                  engine->kills, dom_current_wave(&engine->player, engine->kills),
                  engine->tick, &engine->registry);
        printf("%s\n", buffer);
        return;
    }
    if (mode != NULL && strcmp(mode, "summary") == 0) {
        const char *mode_only[] = {"mode"};
        if (lex_keys(lexed, mode_only, 1, NULL, 0) != NULL) {
            printf("ERR BAD_ARG\n");
            return;
        }
        met_summary(buffer, sizeof(buffer), &engine->player, &engine->registry,
                    engine->score, engine->kills, engine->tick);
        printf("%s\n", buffer);
        return;
    }
    if (mode != NULL && strcmp(mode, "filter") == 0) {
        SearchResult result;
        if (!srch_build(&engine->registry, lexed, &result)) {
            printf("ERR %s\n", result.error);
            return;
        }
        for (int i = 0; i < result.line_count; ++i) {
            printf("%s\n", result.lines[i]);
        }
        return;
    }
    printf("ERR BAD_ARG\n");
}

void ops_boot(Engine *engine) {
    memset(engine, 0, sizeof(*engine));
    jrn_init(&engine->journal);
}

void ops_shutdown(Engine *engine) {
    jrn_free(&engine->journal);
}

void ops_handle(Engine *engine, const char *command, const Lexed *lexed) {
    if (strcmp(command, "INIT") == 0) {
        ops_init(engine, lexed);
        return;
    }
    if (!engine->initialized) {
        printf("ERR NOT_INIT\n");
        return;
    }
    if (strcmp(command, "SPAWN") == 0) {
        ops_spawn(engine, lexed);
    } else if (strcmp(command, "ENGAGE") == 0) {
        ops_engage(engine, lexed);
    } else if (strcmp(command, "SUPPLY") == 0) {
        ops_supply(engine, lexed);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(engine, lexed);
    } else if (strcmp(command, "REPORT") == 0) {
        ops_report(engine, lexed);
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
}
