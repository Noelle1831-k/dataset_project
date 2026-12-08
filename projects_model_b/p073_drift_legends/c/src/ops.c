#include "common.h"

static bool decode(const InputLine *input, FieldSet *fields,
                   const char *const *wanted, int wanted_count) {
    return lex_fields(input, fields) && lex_exact(fields, wanted, wanted_count);
}

static void fail(StatusCode status) {
    printf("ERR %s\n", lex_status(status));
}

void ops_init(Engine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(Engine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

void ops_register(Engine *engine, const InputLine *input) {
    static const char *const wanted[] = {"driver", "car", "speed", "angle", "combo"};
    FieldSet fields;
    if (!decode(input, &fields, wanted, 5)) {
        printf("ERR ARG\n");
        return;
    }
    char driver[DRIVER_LEN];
    int64_t speed = 0, angle = 0, combo = 0;
    const char *car = lex_field(&fields, "car");
    bool valid = lex_parse_word(lex_field(&fields, "driver"), driver, sizeof(driver)) &&
        lex_parse_int(lex_field(&fields, "speed"), 0, 300, &speed) &&
        lex_parse_int(lex_field(&fields, "angle"), 0, 90, &angle) &&
        lex_parse_int(lex_field(&fields, "combo"), 1, 20, &combo) &&
        dom_valid_car(car);
    if (!valid) {
        fail(ST_BAD_ARG);
        return;
    }
    if (reg_find(&engine->registry, driver) != NULL) {
        printf("ERR DUPLICATE\n");
        return;
    }
    Run run;
    dom_build(driver, car, speed, angle, combo, &run);
    jrn_record(&engine->journal, "REGISTER", &engine->registry);
    reg_put(&engine->registry, &run);
    printf("OK REGISTER driver=%s car=%s score=%" PRId64 " class=%s\n",
           run.driver, run.car, run.score, run.grade);
}

void ops_update(Engine *engine, const InputLine *input) {
    static const char *const wanted[] = {"driver", "speed", "angle", "combo"};
    FieldSet fields;
    if (!decode(input, &fields, wanted, 4)) {
        printf("ERR ARG\n");
        return;
    }
    char driver[DRIVER_LEN];
    int64_t speed = 0, angle = 0, combo = 0;
    bool valid = lex_parse_word(lex_field(&fields, "driver"), driver, sizeof(driver)) &&
        lex_parse_int(lex_field(&fields, "speed"), 0, 300, &speed) &&
        lex_parse_int(lex_field(&fields, "angle"), 0, 90, &angle) &&
        lex_parse_int(lex_field(&fields, "combo"), 1, 20, &combo);
    if (!valid) {
        fail(ST_BAD_ARG);
        return;
    }
    Run *old = reg_find(&engine->registry, driver);
    if (old == NULL) {
        fail(ST_NOT_FOUND);
        return;
    }
    char car[8];
    snprintf(car, sizeof(car), "%s", old->car);
    jrn_record(&engine->journal, "UPDATE", &engine->registry);
    Run run;
    dom_build(driver, car, speed, angle, combo, &run);
    reg_put(&engine->registry, &run);
    printf("OK UPDATE driver=%s score=%" PRId64 " class=%s\n",
           run.driver, run.score, run.grade);
}

void ops_remove(Engine *engine, const InputLine *input) {
    static const char *const wanted[] = {"driver"};
    FieldSet fields;
    if (!decode(input, &fields, wanted, 1)) {
        printf("ERR ARG\n");
        return;
    }
    char driver[DRIVER_LEN];
    if (!lex_parse_word(lex_field(&fields, "driver"), driver, sizeof(driver))) {
        fail(ST_BAD_ARG);
        return;
    }
    if (reg_find(&engine->registry, driver) == NULL) {
        fail(ST_NOT_FOUND);
        return;
    }
    jrn_record(&engine->journal, "REMOVE", &engine->registry);
    reg_drop(&engine->registry, driver);
    printf("OK REMOVE driver=%s\n", driver);
}

void ops_rollback(Engine *engine, const InputLine *input) {
    static const char *const wanted[] = {"steps"};
    FieldSet fields;
    if (!decode(input, &fields, wanted, 1)) {
        printf("ERR ARG\n");
        return;
    }
    int64_t steps = 0;
    if (!lex_parse_int(lex_field(&fields, "steps"), 1, 50, &steps)) {
        fail(ST_BAD_ARG);
        return;
    }
    if (jrn_depth(&engine->journal) == 0) {
        fail(ST_EMPTY);
        return;
    }
    int applied = jrn_rollback(&engine->journal, &engine->registry, (int)steps);
    printf("OK ROLLBACK applied=%d count=%d\n", applied, engine->registry.count);
}
