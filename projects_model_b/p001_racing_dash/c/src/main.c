#include "common.h"

static int allowed_key(const char *key, const char *const *allowed, int count)
{
    int index;
    for (index = 0; index < count; index++) {
        if (strcmp(key, allowed[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

static int has_unknown(const ParsedLine *line, const char *const *allowed,
                       int count)
{
    int index;
    for (index = 0; index < line->arg_count; index++) {
        if (!allowed_key(line->keys[index], allowed, count)) {
            return 1;
        }
    }
    return 0;
}

static int has_missing(const ParsedLine *line, const char *const *required,
                       int count)
{
    int index;
    for (index = 0; index < count; index++) {
        if (lex_arg(line, required[index]) == NULL) {
            return 1;
        }
    }
    return 0;
}

static void upper_text(char *text)
{
    size_t index;
    for (index = 0; text[index] != '\0'; index++) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

static void lower_text(char *text)
{
    size_t index;
    for (index = 0; text[index] != '\0'; index++) {
        text[index] = (char)tolower((unsigned char)text[index]);
    }
}

static void handle_report(Engine *engine, const ParsedLine *line, char *out,
                          size_t capacity)
{
    static const char *const state_keys[] = {"view"};
    static const char *const standing_keys[] = {
        "view", "status", "min_energy", "sort", "top"
    };
    const char *view = lex_arg(line, "view");
    if (view == NULL) {
        view = "state";
    }
    if (strcmp(view, "state") == 0) {
        if (has_unknown(line, state_keys, 1)) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        met_render_state(&engine->race, &engine->registry,
                         jrn_size(&engine->journal), out, capacity);
        return;
    }
    if (strcmp(view, "stats") == 0) {
        Car *cars[MAX_CARS];
        const Car *const_cars[MAX_CARS];
        int count;
        int index;
        if (has_unknown(line, state_keys, 1)) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        count = reg_all(&engine->registry, cars, MAX_CARS);
        if (count == 0) {
            snprintf(out, capacity, "ERR NO_CARS");
            return;
        }
        for (index = 0; index < count; index++) {
            const_cars[index] = cars[index];
        }
        met_render_stats(const_cars, count, out, capacity);
        return;
    }
    if (strcmp(view, "standings") != 0) {
        snprintf(out, capacity, "ERR BAD_ARG");
        return;
    }
    if (has_unknown(line, standing_keys, 5)) {
        snprintf(out, capacity, "ERR BAD_ARG");
        return;
    }
    {
        const char *raw_status = lex_arg(line, "status");
        char status[20];
        const char *raw_sort = lex_arg(line, "sort");
        char mode[20];
        const char *raw_min = lex_arg(line, "min_energy");
        const char *raw_top = lex_arg(line, "top");
        int64_t min_energy = 0;
        int64_t top_k = 0;
        Car *cars[MAX_CARS];
        const Car *ranked[MAX_CARS];
        int count;
        int shown;
        if (raw_status != NULL) {
            snprintf(status, sizeof(status), "%s", raw_status);
            upper_text(status);
            if (strcmp(status, "ACTIVE") != 0 &&
                strcmp(status, "FINISHED") != 0 &&
                strcmp(status, "RETIRED") != 0) {
                snprintf(out, capacity, "ERR BAD_ARG");
                return;
            }
        } else {
            status[0] = '\0';
        }
        if (lex_parse_int(raw_min == NULL ? "0" : raw_min, 0, 100,
                          &min_energy) != ST_OK ||
            lex_parse_int(raw_top == NULL ? "20" : raw_top, 1, 20,
                          &top_k) != ST_OK) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        snprintf(mode, sizeof(mode), "%s", raw_sort == NULL ? "total" : raw_sort);
        lower_text(mode);
        if (strcmp(mode, "total") != 0 && strcmp(mode, "energy") != 0 &&
            strcmp(mode, "laps") != 0 && strcmp(mode, "name") != 0) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        count = reg_all(&engine->registry, cars, MAX_CARS);
        for (int index = 0; index < count; index++) {
            ranked[index] = cars[index];
        }
        shown = srch_leaderboard(ranked, count,
                                 status[0] == '\0' ? NULL : status, min_energy,
                                 mode, ranked, (int)top_k);
        met_render_standings(ranked, shown, (int)top_k, out, capacity);
    }
}

static void dispatch(Engine *engine, const ParsedLine *line, char *out,
                     size_t capacity)
{
    static const char *const init_keys[] = {"track", "laps"};
    static const char *const register_keys[] = {"car", "name", "power", "grip"};
    static const char *const grid_keys[] = {"car", "lane"};
    static const char *const step_keys[] = {"n"};
    static const char *const attack_keys[] = {"car", "target"};
    static const char *const undo_keys[] = {"n"};
    const char *command = line->command;
    if (strcmp(command, "INIT") == 0) {
        char track[MAX_NAME + 1];
        int64_t laps = 0;
        if (has_unknown(line, init_keys, 2)) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        if (has_missing(line, init_keys, 2)) {
            snprintf(out, capacity, "ERR MISSING_ARG");
            return;
        }
        if (!lex_valid_name(lex_arg(line, "track"), 1, MAX_NAME, track) ||
            lex_parse_int(lex_arg(line, "laps"), 1, 9, &laps) != ST_OK) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        if (engine->race.initialized) {
            snprintf(out, capacity, "ERR ALREADY_INIT");
            return;
        }
        ops_init(engine, track, laps, out, capacity);
        return;
    }
    if (strcmp(command, "REGISTER") == 0) {
        char car_id[MAX_ID + 1];
        char name[MAX_NAME + 1];
        int64_t power = 0;
        int64_t grip = 0;
        if (has_unknown(line, register_keys, 4)) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        if (has_missing(line, register_keys, 4)) {
            snprintf(out, capacity, "ERR MISSING_ARG");
            return;
        }
        if (!lex_valid_id(lex_arg(line, "car"), car_id) ||
            !lex_valid_name(lex_arg(line, "name"), 1, MAX_NAME, name) ||
            lex_parse_int(lex_arg(line, "power"), 40, 100, &power) != ST_OK ||
            lex_parse_int(lex_arg(line, "grip"), 20, 90, &grip) != ST_OK) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        ops_register(engine, car_id, name, power, grip, out, capacity);
        return;
    }
    if (strcmp(command, "GRID") == 0) {
        char car_id[MAX_ID + 1];
        int64_t lane = 0;
        if (has_unknown(line, grid_keys, 2)) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        if (has_missing(line, grid_keys, 2)) {
            snprintf(out, capacity, "ERR MISSING_ARG");
            return;
        }
        if (!lex_valid_id(lex_arg(line, "car"), car_id) ||
            lex_parse_int(lex_arg(line, "lane"), 1, 4, &lane) != ST_OK) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        ops_grid(engine, car_id, lane, out, capacity);
        return;
    }
    if (strcmp(command, "STEP") == 0) {
        int64_t ticks = 0;
        if (has_unknown(line, step_keys, 1)) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        if (has_missing(line, step_keys, 1)) {
            snprintf(out, capacity, "ERR MISSING_ARG");
            return;
        }
        if (lex_parse_int(lex_arg(line, "n"), 1, 50, &ticks) != ST_OK) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        ops_step(engine, ticks, out, capacity);
        return;
    }
    if (strcmp(command, "ATTACK") == 0) {
        char attacker[MAX_ID + 1];
        char target[MAX_ID + 1];
        if (has_unknown(line, attack_keys, 2)) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        if (has_missing(line, attack_keys, 2)) {
            snprintf(out, capacity, "ERR MISSING_ARG");
            return;
        }
        if (!lex_valid_id(lex_arg(line, "car"), attacker) ||
            !lex_valid_id(lex_arg(line, "target"), target)) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        ops_attack(engine, attacker, target, out, capacity);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        int64_t steps = 0;
        if (has_unknown(line, undo_keys, 1)) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        if (lex_parse_int(lex_arg(line, "n") == NULL ? "1" :
                          lex_arg(line, "n"), 1, 20, &steps) != ST_OK) {
            snprintf(out, capacity, "ERR BAD_ARG");
            return;
        }
        ops_undo(engine, steps, out, capacity);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        handle_report(engine, line, out, capacity);
        return;
    }
    snprintf(out, capacity, "ERR UNKNOWN_COMMAND");
}

int main(void)
{
    Engine engine;
    char line[4096];
    char out[4096];
    memset(&engine, 0, sizeof(engine));
    snprintf(engine.race.track, sizeof(engine.race.track), "none");
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        lex_decode(line, &parsed);
        if (parsed.blank) {
            continue;
        }
        if (parsed.error[0] != '\0') {
            printf("ERR %s\n", parsed.error);
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        dispatch(&engine, &parsed, out, sizeof(out));
        printf("%s\n", out);
    }
    return 0;
}
