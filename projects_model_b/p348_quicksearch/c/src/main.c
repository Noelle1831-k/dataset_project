#include "common.h"

static StatusCode handle_command(OpEngine *engine, const SplitLine *line) {
    if (strcmp(line->command, "EXIT") == 0 ||
        strcmp(line->command, "QUIT") == 0) {
        if (line->argc > 0) {
            return ST_BAD_ARG;
        }
        printf("BYE\n");
        return ST_OK;
    }
    const char *known[] = {"REGISTER", "UPDATE", "REMOVE", "SEARCH",
                           "FILTER", "ROLLBACK"};
    bool recognized = false;
    for (size_t index = 0; index < 6; index += 1) {
        if (strcmp(line->command, known[index]) == 0) {
            recognized = true;
        }
    }
    if (!recognized) {
        return ST_UNKNOWN;
    }
    Pair pairs[PAIR_MAX_COUNT];
    int pair_count = 0;
    StatusCode status = ST_OK;
    if (!lex_decode_pairs(line->args, line->argc, pairs, &pair_count, &status)) {
        return status;
    }
    char success[128];
    success[0] = '\0';
    if (strcmp(line->command, "REGISTER") == 0) {
        status = ops_register(engine, pairs, pair_count, success, sizeof(success));
    } else if (strcmp(line->command, "UPDATE") == 0) {
        status = ops_update(engine, pairs, pair_count, success, sizeof(success));
    } else if (strcmp(line->command, "REMOVE") == 0) {
        status = ops_remove(engine, pairs, pair_count, success, sizeof(success));
    } else if (strcmp(line->command, "ROLLBACK") == 0) {
        status = ops_rollback(engine, pairs, pair_count, success, sizeof(success));
    } else if (strcmp(line->command, "SEARCH") == 0) {
        SearchSpec spec;
        status = srch_parse_search(pairs, pair_count, &spec);
        if (status == ST_OK) {
            RankedBook ranked[REG_MAX_BOOKS];
            Book chosen[REG_MAX_BOOKS];
            int hits = srch_search(reg_data(engine->registry),
                                   reg_count(engine->registry), &spec, ranked);
            for (int index = 0; index < hits; index += 1) {
                chosen[index] = ranked[index].book;
            }
            Stats stats;
            met_evaluate(chosen, hits, &stats);
            char buffer[1024];
            met_render_header(buffer, sizeof(buffer), "SEARCH", hits);
            printf("%s\n", buffer);
            for (int index = 0; index < hits; index += 1) {
                met_render_book(buffer, sizeof(buffer), &ranked[index].book,
                                ranked[index].score);
                printf("%s\n", buffer);
            }
            met_render_stats(buffer, sizeof(buffer), &stats);
            printf("%s\n", buffer);
        }
    } else {
        FilterSpec spec;
        status = srch_parse_filter(pairs, pair_count, &spec);
        if (status == ST_OK) {
            Book selected[REG_MAX_BOOKS];
            int count = srch_filter(reg_data(engine->registry),
                                    reg_count(engine->registry), &spec, selected);
            Stats stats;
            met_evaluate(selected, count, &stats);
            char buffer[1024];
            met_render_header(buffer, sizeof(buffer), "FILTER", count);
            printf("%s\n", buffer);
            for (int index = 0; index < count; index += 1) {
                met_render_book(buffer, sizeof(buffer), &selected[index], 0);
                printf("%s\n", buffer);
            }
            met_render_stats(buffer, sizeof(buffer), &stats);
            printf("%s\n", buffer);
        }
    }
    if (status == ST_OK && success[0] != '\0') {
        printf("%s\n", success);
    }
    return status;
}

int main(void) {
    Registry registry;
    Journal journal;
    OpEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    char raw[1024];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        SplitLine line;
        lex_parse_line(raw, &line);
        if (line.blank) {
            continue;
        }
        StatusCode status = handle_command(&engine, &line);
        if (status != ST_OK) {
            printf("ERR %s\n", st_name(status));
        }
        bool stop = (strcmp(line.command, "EXIT") == 0 ||
                     strcmp(line.command, "QUIT") == 0) && status == ST_OK;
        if (stop) {
            break;
        }
    }
    jrn_destroy(&journal);
    return 0;
}
