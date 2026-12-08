#include "common.h"

static const char *const K_RESCUE[] = {"id", "species", "habitat", "health"};
static const char *const K_CARE[] = {"id", "kind", "units"};
static const char *const K_RELEASE[] = {"id"};
static const char *const K_ROLLBACK[] = {"steps"};
static const char *const K_FILTER[] = {"species", "habitat", "status", "min_wellness"};
static const char *const K_LEADERBOARD[] = {"top"};
static const char *const K_STATS[] = {"total"};

static bool known_command(const char *command)
{
    static const char *const COMMANDS[] = {"RESCUE", "CARE", "RELEASE", "ROLLBACK",
                                           "FILTER", "LEADERBOARD", "STATS", "EXIT",
                                           "QUIT"};
    size_t index;
    for (index = 0; index < sizeof(COMMANDS) / sizeof(COMMANDS[0]); index++) {
        if (strcmp(command, COMMANDS[index]) == 0) {
            return true;
        }
    }
    return false;
}

static StatusCode require_key(const Args *args, const char *key)
{
    return lex_args_has(args, key) ? ST_OK : ST_SYNTAX;
}

static StatusCode handle_rescue(Engine *engine, const Args *args)
{
    char ident[NAME_LEN];
    char species[SPECIES_LEN];
    char habitat[HABITAT_LEN];
    char out[OUT_LEN];
    int64_t health = 0;
    StatusCode status;

    status = lex_validate_keys(args, K_RESCUE, 4);
    if (status != ST_OK) {
        return status;
    }
    if (require_key(args, "id") != ST_OK || require_key(args, "species") != ST_OK ||
        require_key(args, "habitat") != ST_OK || require_key(args, "health") != ST_OK) {
        return ST_SYNTAX;
    }
    status = lex_decode_id(lex_args_get(args, "id"), ident);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_choice(lex_args_get(args, "species"), K_SPECIES,
                               K_SPECIES_COUNT, species);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_choice(lex_args_get(args, "habitat"), K_HABITATS,
                               K_HABITATS_COUNT, habitat);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(lex_args_get(args, "health"), 0, 100, &health);
    if (status != ST_OK) {
        return status;
    }
    status = ops_rescue(engine, ident, species, habitat, health, out, sizeof(out));
    if (status == ST_OK) {
        printf("%s\n", out);
    }
    return status;
}

static StatusCode handle_care(Engine *engine, const Args *args)
{
    char ident[NAME_LEN];
    char kind[KEY_LEN];
    char out[OUT_LEN];
    int64_t units = 0;
    StatusCode status;

    status = lex_validate_keys(args, K_CARE, 3);
    if (status != ST_OK) {
        return status;
    }
    if (require_key(args, "id") != ST_OK || require_key(args, "kind") != ST_OK ||
        require_key(args, "units") != ST_OK) {
        return ST_SYNTAX;
    }
    status = lex_decode_id(lex_args_get(args, "id"), ident);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_choice(lex_args_get(args, "kind"), K_CARE_KINDS,
                               K_CARE_KINDS_COUNT, kind);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(lex_args_get(args, "units"), 1, 9, &units);
    if (status != ST_OK) {
        return status;
    }
    status = ops_care(engine, ident, kind, units, out, sizeof(out));
    if (status == ST_OK) {
        printf("%s\n", out);
    }
    return status;
}

static StatusCode handle_release(Engine *engine, const Args *args)
{
    char ident[NAME_LEN];
    char out[OUT_LEN];
    StatusCode status;

    status = lex_validate_keys(args, K_RELEASE, 1);
    if (status != ST_OK) {
        return status;
    }
    if (require_key(args, "id") != ST_OK) {
        return ST_SYNTAX;
    }
    status = lex_decode_id(lex_args_get(args, "id"), ident);
    if (status != ST_OK) {
        return status;
    }
    status = ops_release(engine, ident, out, sizeof(out));
    if (status == ST_OK) {
        printf("%s\n", out);
    }
    return status;
}

static StatusCode handle_rollback(Engine *engine, const Args *args)
{
    int64_t steps = 0;
    StatusCode status;

    status = lex_validate_keys(args, K_ROLLBACK, 1);
    if (status != ST_OK) {
        return status;
    }
    if (require_key(args, "steps") != ST_OK) {
        return ST_SYNTAX;
    }
    status = lex_decode_int(lex_args_get(args, "steps"), 1, 512, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_replay(engine->journal, engine->registry, steps);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ROLLBACK steps=%" PRId64 " depth=%d\n", steps,
           jrn_depth(engine->journal));
    return ST_OK;
}

static StatusCode handle_filter(Engine *engine, const Args *args)
{
    FilterArgs filter;
    Animal rows[MAX_ANIMALS];
    char species[SPECIES_LEN];
    char habitat[HABITAT_LEN];
    char status_name[KEY_LEN];
    char out[OUT_LEN];
    int count;
    int index;
    StatusCode status;

    status = lex_validate_keys(args, K_FILTER, 4);
    if (status != ST_OK) {
        return status;
    }
    if (lex_args_has(args, "species")) {
        status = lex_decode_choice(lex_args_get(args, "species"), K_SPECIES,
                                   K_SPECIES_COUNT, species);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_args_has(args, "habitat")) {
        status = lex_decode_choice(lex_args_get(args, "habitat"), K_HABITATS,
                                   K_HABITATS_COUNT, habitat);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_args_has(args, "status")) {
        status = lex_decode_choice(lex_args_get(args, "status"), K_STATUSES,
                                   K_STATUSES_COUNT, status_name);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_args_has(args, "min_wellness")) {
        int64_t floor = 0;
        status = lex_decode_int(lex_args_get(args, "min_wellness"), 0, 100, &floor);
        if (status != ST_OK) {
            return status;
        }
    }
    srch_build_filter(args, &filter);
    count = srch_filter(engine->registry, &filter, rows, MAX_ANIMALS);
    printf("OK FILTER count=%d\n", count);
    for (index = 0; index < count; index++) {
        met_render_row(&rows[index], out, sizeof(out));
        printf("%s\n", out);
    }
    return ST_OK;
}

static StatusCode handle_leaderboard(Engine *engine, const Args *args)
{
    Animal rows[MAX_ANIMALS];
    char out[OUT_LEN];
    int64_t top = 0;
    int count;
    int index;
    StatusCode status;

    status = lex_validate_keys(args, K_LEADERBOARD, 1);
    if (status != ST_OK) {
        return status;
    }
    if (require_key(args, "top") != ST_OK) {
        return ST_SYNTAX;
    }
    status = lex_decode_int(lex_args_get(args, "top"), 1, 50, &top);
    if (status != ST_OK) {
        return status;
    }
    count = srch_rank(engine->registry, (int)top, rows, MAX_ANIMALS);
    printf("OK LEADERBOARD count=%d\n", count);
    for (index = 0; index < count; index++) {
        met_render_row(&rows[index], out, sizeof(out));
        printf("%s\n", out);
    }
    return ST_OK;
}

static StatusCode handle_stats(Engine *engine, const Args *args)
{
    char out[OUT_LEN];
    if (lex_validate_keys(args, K_STATS, 0) != ST_OK) {
        return ST_SYNTAX;
    }
    met_summarize(engine->registry, out, sizeof(out));
    printf("%s\n", out);
    return ST_OK;
}

static StatusCode handle(Engine *engine, const char *command, const Args *args)
{
    if (strcmp(command, "RESCUE") == 0) {
        return handle_rescue(engine, args);
    }
    if (strcmp(command, "CARE") == 0) {
        return handle_care(engine, args);
    }
    if (strcmp(command, "RELEASE") == 0) {
        return handle_release(engine, args);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return handle_rollback(engine, args);
    }
    if (strcmp(command, "FILTER") == 0) {
        return handle_filter(engine, args);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return handle_leaderboard(engine, args);
    }
    if (strcmp(command, "STATS") == 0) {
        return handle_stats(engine, args);
    }
    return ST_UNKNOWN;
}

int main(void)
{
    Registry registry;
    Journal journal;
    Engine engine;
    Args args;
    char command[COMMAND_LEN];
    char line[LINE_LEN];
    StatusCode status;

    reg_init(&registry);
    if (jrn_init(&journal, JOURNAL_LIMIT) != ST_OK) {
        fprintf(stderr, "journal allocation failed\n");
        return 1;
    }
    engine.registry = &registry;
    engine.journal = &journal;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        status = lex_parse(line, command, &args);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_code(status));
            continue;
        }
        if (command[0] == '\0') {
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        if (!known_command(command)) {
            printf("ERR UNKNOWN\n");
            continue;
        }
        status = handle(&engine, command, &args);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_code(status));
        }
    }
    jrn_free(&journal);
    return 0;
}
