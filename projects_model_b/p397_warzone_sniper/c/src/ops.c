#include "common.h"

static const char *const INIT_KEYS[] = {"difficulty", "wind", "visibility", "ammo", "seed"};
static const char *const TARGET_KEYS[] = {"id", "distance", "threat", "priority", "armor"};
static const char *const ENGAGE_KEYS[] = {"id", "aim"};

static void ops_fail(char *err, size_t cap, const char *code) {
    snprintf(err, cap, "%s", code);
}

static int64_t ops_accuracy(const Engine *engine, const Target *target, int64_t aim) {
    int64_t value = 6000 + aim * 35;
    const int64_t range = target->distance > 300 ? target->distance - 300 : 0;
    value -= range * 2;
    value -= llabs(engine->mission.wind) * 40;
    value -= (100 - engine->mission.visibility) * 20;
    value -= engine->mission.difficulty * 100;
    if (value < 50) {
        return 50;
    }
    if (value > 9900) {
        return 9900;
    }
    return value;
}

static int64_t ops_dispersion(const Engine *engine, const Target *target) {
    int64_t value = engine->mission.seed * 1103515245;
    value += engine->mission.shots * 12345;
    value += dom_ident_checksum(target->ident) * 7919;
    value += 65537;
    return value % 10000;
}

void ops_engine_init(Engine *engine) {
    engine->mission = dom_make_mission();
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

StatusCode ops_initialize(Engine *engine, const LexLine *line, Response *response,
                          char *err, size_t err_cap) {
    if (lex_ensure_keys(line, INIT_KEYS, 5, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    int64_t difficulty = 0;
    int64_t wind = 0;
    int64_t visibility = 0;
    int64_t ammo = 0;
    int64_t seed = 0;
    if (lex_optional_int(line, "difficulty", 1, 5, 2, &difficulty, err, err_cap) != ST_OK ||
        lex_optional_int(line, "wind", -50, 50, 0, &wind, err, err_cap) != ST_OK ||
        lex_optional_int(line, "visibility", 1, 100, 80, &visibility, err, err_cap) != ST_OK ||
        lex_optional_int(line, "ammo", 1, 100, 30, &ammo, err, err_cap) != ST_OK ||
        lex_optional_int(line, "seed", 0, 999999, 0, &seed, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    engine->mission = dom_make_mission();
    engine->mission.initialized = true;
    engine->mission.difficulty = difficulty;
    engine->mission.wind = wind;
    engine->mission.visibility = visibility;
    engine->mission.ammo = ammo;
    engine->mission.seed = seed;
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    char output[RES_LINE_MAX];
    snprintf(output, sizeof(output),
             "MISSION difficulty=%" PRId64 " wind=%" PRId64 " visibility=%" PRId64
             " ammo=%" PRId64 " seed=%" PRId64 " targets=0 status=ACTIVE",
             difficulty, wind, visibility, ammo, seed);
    out_add_line(response, output);
    return ST_OK;
}

StatusCode ops_add_target(Engine *engine, const LexLine *line, Response *response,
                          char *err, size_t err_cap) {
    if (lex_ensure_keys(line, TARGET_KEYS, 5, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *ident = NULL;
    if (lex_require_text(line, "id", ID_MAX, &ident, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (!dom_valid_ident(ident)) {
        ops_fail(err, err_cap, "BAD_ARG");
        return ST_BAD_ARG;
    }
    int64_t distance = 0;
    int64_t threat = 0;
    int64_t priority = 0;
    int64_t armor = 0;
    if (lex_require_int(line, "distance", 100, 2500, &distance, err, err_cap) != ST_OK ||
        lex_require_int(line, "threat", 0, 100, &threat, err, err_cap) != ST_OK ||
        lex_require_int(line, "priority", 1, 5, &priority, err, err_cap) != ST_OK ||
        lex_optional_int(line, "armor", 0, 20, 1, &armor, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (!engine->mission.initialized) {
        ops_fail(err, err_cap, "NO_MISSION");
        return ST_BAD_ARG;
    }
    if (engine->mission.state != MS_ACTIVE) {
        ops_fail(err, err_cap, "MISSION_END");
        return ST_BAD_ARG;
    }
    if (reg_find(&engine->registry, ident) != NULL) {
        ops_fail(err, err_cap, "DUPLICATE");
        return ST_BAD_ARG;
    }
    if (reg_total(&engine->registry) >= MAX_TARGETS) {
        ops_fail(err, err_cap, "FULL");
        return ST_BAD_ARG;
    }
    Target target;
    if (dom_build_target(ident, distance, threat, priority, armor, &target,
                         err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    jrn_record(&engine->journal, "TARGET", &engine->mission, &engine->registry);
    if (reg_add(&engine->registry, &target, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    char output[RES_LINE_MAX];
    snprintf(output, sizeof(output),
             "TARGET id=%s distance=%" PRId64 " threat=%" PRId64
             " priority=%" PRId64 " armor=%" PRId64 " hp=%" PRId64 " status=ACTIVE",
             ident, distance, threat, priority, armor, target.hp);
    out_add_line(response, output);
    return ST_OK;
}

StatusCode ops_engage(Engine *engine, const LexLine *line, Response *response,
                      char *err, size_t err_cap) {
    if (lex_ensure_keys(line, ENGAGE_KEYS, 2, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *ident = NULL;
    int64_t aim = 0;
    if (lex_require_text(line, "id", ID_MAX, &ident, err, err_cap) != ST_OK ||
        lex_require_int(line, "aim", 0, 100, &aim, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (!engine->mission.initialized) {
        ops_fail(err, err_cap, "NO_MISSION");
        return ST_BAD_ARG;
    }
    if (engine->mission.state != MS_ACTIVE) {
        ops_fail(err, err_cap, "MISSION_END");
        return ST_BAD_ARG;
    }
    Target *target = reg_require(&engine->registry, ident, err, err_cap);
    if (target == NULL) {
        return ST_BAD_ARG;
    }
    if (target->state != TS_ACTIVE) {
        ops_fail(err, err_cap, "TARGET_DOWN");
        return ST_BAD_ARG;
    }
    if (engine->mission.ammo <= 0) {
        ops_fail(err, err_cap, "NO_AMMO");
        return ST_BAD_ARG;
    }
    const int64_t accuracy = ops_accuracy(engine, target, aim);
    const int64_t roll = ops_dispersion(engine, target);
    const bool hit = roll < accuracy;
    const int head = (hit && roll * 5 < accuracy) ? 1 : 0;
    jrn_record(&engine->journal, "ENGAGE", &engine->mission, &engine->registry);
    int64_t damage = 0;
    if (hit) {
        damage = 15 + accuracy / 150 + target->priority * 2;
        if (head == 1) {
            damage += 40;
        }
        target->hp -= damage;
        if (target->hp < 0) {
            target->hp = 0;
        }
        ++engine->mission.hits;
        if (target->hp == 0) {
            target->state = TS_ELIMINATED;
            ++engine->mission.kills;
            reg_mark_eliminated(&engine->registry);
            const bool one_shot = target->shots == 0;
            int64_t reward = target->priority * 150 + target->threat * 5;
            const int64_t bonus_range = target->distance < 2000 ? 2000 - target->distance : 0;
            reward += bonus_range / 10;
            reward += one_shot ? 100 : 0;
            engine->mission.score += reward;
            if (reg_active_count(&engine->registry) == 0) {
                engine->mission.score += 500;
                engine->mission.state = MS_COMPLETED;
            }
        }
    } else {
        ++engine->mission.misses;
        const int64_t gain = 6 + target->threat / 10 + engine->mission.difficulty * 3;
        engine->mission.exposure += gain;
        if (engine->mission.exposure > 100) {
            engine->mission.exposure = 100;
        }
        if (engine->mission.exposure >= 100) {
            engine->mission.state = MS_FAILED;
        }
    }
    ++target->shots;
    if (accuracy > target->best) {
        target->best = accuracy;
    }
    ++engine->mission.shots;
    --engine->mission.ammo;
    char output[RES_LINE_MAX];
    snprintf(output, sizeof(output),
             "SHOT id=%s hit=%d head=%d damage=%" PRId64 " hp=%" PRId64
             " status=%s ammo=%" PRId64 " accuracy=%" PRId64 " roll=%" PRId64
             " exposure=%" PRId64 " score=%" PRId64 " mission=%s",
             ident, hit ? 1 : 0, head, damage, target->hp,
             dom_target_label(target->state), engine->mission.ammo, accuracy, roll,
             engine->mission.exposure, engine->mission.score,
             dom_mission_label(engine->mission.state));
    out_add_line(response, output);
    return ST_OK;
}

StatusCode ops_undo(Engine *engine, const LexLine *line, Response *response,
                    char *err, size_t err_cap) {
    if (lex_require_no_args(line, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    char label[16];
    if (jrn_undo(&engine->journal, &engine->mission, &engine->registry,
                 label, sizeof(label), err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    char output[RES_LINE_MAX];
    snprintf(output, sizeof(output),
             "UNDO action=%s ammo=%" PRId64 " score=%" PRId64 " targets=%d status=%s",
             label, engine->mission.ammo, engine->mission.score,
             reg_total(&engine->registry), dom_mission_label(engine->mission.state));
    out_add_line(response, output);
    return ST_OK;
}

StatusCode ops_report(const Engine *engine, const LexLine *line, Response *response,
                      char *err, size_t err_cap) {
    if (lex_require_no_args(line, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (!engine->mission.initialized) {
        ops_fail(err, err_cap, "NO_MISSION");
        return ST_BAD_ARG;
    }
    int64_t accuracy = 0;
    if (engine->mission.shots > 0) {
        accuracy = engine->mission.hits * 10000 / engine->mission.shots;
    }
    char output[RES_LINE_MAX];
    snprintf(output, sizeof(output),
             "REPORT status=%s score=%" PRId64 " kills=%" PRId64 " shots=%" PRId64
             " hits=%" PRId64 " misses=%" PRId64 " ammo=%" PRId64
             " exposure=%" PRId64 " active=%d total=%d accuracy=%" PRId64,
             dom_mission_label(engine->mission.state), engine->mission.score,
             engine->mission.kills, engine->mission.shots, engine->mission.hits,
             engine->mission.misses, engine->mission.ammo, engine->mission.exposure,
             reg_active_count(&engine->registry), reg_total(&engine->registry), accuracy);
    out_add_line(response, output);
    return ST_OK;
}
