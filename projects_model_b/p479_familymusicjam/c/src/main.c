#include "common.h"

static StatusCode handle_filter(const Args *args, const Registry *registry) {
    char instrument[8];
    if (!dom_valid_instrument(args_get(args, "instrument"), instrument, sizeof(instrument))) {
        return ST_BAD_ARG;
    }
    bool has_min_level = false;
    int64_t min_level = 0;
    if (args_has(args, "minlevel")) {
        if (!lex_to_int(args_get(args, "minlevel"), FMJ_LEVEL_MIN, FMJ_LEVEL_MAX, &min_level)) {
            return ST_BAD_ARG;
        }
        has_min_level = true;
    }
    bool has_max_tempo = false;
    int64_t max_tempo = 0;
    if (args_has(args, "maxtempo")) {
        if (!lex_to_int(args_get(args, "maxtempo"), FMJ_TEMPO_MIN, FMJ_TEMPO_MAX, &max_tempo)) {
            return ST_BAD_ARG;
        }
        has_max_tempo = true;
    }
    char mode_name[FMJ_TOKEN_MAX];
    const char *raw_sort = args_get(args, "sort");
    if (raw_sort == NULL) {
        strcpy(mode_name, "score");
    } else {
        lex_lower_copy(raw_sort, mode_name, sizeof(mode_name));
    }
    const int mode = srch_mode_from_name(mode_name);
    if (mode < 0) {
        return ST_BAD_ARG;
    }
    int count = 0;
    Track *rows = srch_filter(registry, instrument, has_min_level, min_level,
                              has_max_tempo, max_tempo, mode, &count);
    printf("FILTER count=%d\n", count);
    for (int i = 0; i < count; i += 1) {
        met_print_row(&rows[i]);
    }
    free(rows);
    return ST_OK;
}

static StatusCode handle_leaderboard(const Args *args, const Registry *registry) {
    int64_t limit = 0;
    if (!lex_to_int(args_get(args, "k"), 1, FMJ_ABS_MAX, &limit)) {
        return ST_BAD_ARG;
    }
    int count = 0;
    Track *rows = srch_top_k(registry, limit, &count);
    if (count == 0) {
        free(rows);
        return ST_EMPTY;
    }
    printf("LEADERBOARD count=%d\n", count);
    for (int i = 0; i < count; i += 1) {
        met_print_rank(i + 1, &rows[i]);
    }
    free(rows);
    return ST_OK;
}

static StatusCode handle_inspect(const Args *args, const Registry *registry) {
    const Track *track = reg_find(registry, args_get(args, "id"));
    if (track == NULL) {
        return ST_NOT_FOUND;
    }
    met_print_track(track);
    return ST_OK;
}

static StatusCode dispatch_command(const char *command, const Args *args,
                                   OpsContext *context, const Registry *registry,
                                   const JournalLog *journal) {
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(context, args);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(context, args);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(context, args);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(context, args);
    }
    if (strcmp(command, "FILTER") == 0) {
        return handle_filter(args, registry);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return handle_leaderboard(args, registry);
    }
    if (strcmp(command, "INSPECT") == 0) {
        return handle_inspect(args, registry);
    }
    if (strcmp(command, "REPORT") == 0) {
        if (registry->count == 0) {
            return ST_EMPTY;
        }
        met_print_report(registry, journal);
        return ST_OK;
    }
    return ST_UNKNOWN_CMD;
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OpsContext context;
    reg_init(&registry);
    jrn_init(&journal);
    context.registry = &registry;
    context.journal = &journal;
    char line[1024];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        if (!lex_split(line, &parsed)) {
            if (parsed.status != ST_OK) {
                printf("ERR %s\n", lex_status_text(parsed.status));
            }
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.token_count > 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        if (!lex_known_command(parsed.command)) {
            printf("ERR UNKNOWN_CMD\n");
            continue;
        }
        Args args;
        StatusCode err = ST_OK;
        if (!lex_decode(&parsed, &args, &err)) {
            printf("ERR %s\n", lex_status_text(err));
            continue;
        }
        const StatusCode status = dispatch_command(parsed.command, &args, &context,
                                                   &registry, &journal);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
