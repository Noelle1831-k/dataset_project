#include "common.h"

static void main_error(const char *code) {
    printf("ERR %s\n", code);
}

static int handle_command(const ParsedLine *parsed, Registry *registry, Engine *engine) {
    const char *command = parsed->command;
    if (strcmp(command, "QUIT") == 0 || strcmp(command, "EXIT") == 0) {
        return 1;
    }
    if (strcmp(command, "INIT") == 0) {
        StartResult result = ops_start(engine, parsed->args, parsed->nargs);
        if (!result.ok) {
            main_error(st_code_name(result.status));
        } else {
            met_print_init(&result);
        }
        return 0;
    }
    if (strcmp(command, "SWAP") == 0) {
        SwapResult result = ops_swap(engine, parsed->args[0], parsed->args[1],
                                     parsed->args[2], parsed->args[3]);
        if (!result.ok) {
            main_error(st_code_name(result.status));
        } else {
            met_print_swap(&result);
        }
        return 0;
    }
    if (strcmp(command, "UNDO") == 0) {
        UndoResult result = ops_undo(engine);
        if (!result.ok) {
            main_error(st_code_name(result.status));
        } else {
            met_print_undo(&result);
        }
        return 0;
    }
    if (strcmp(command, "FILTER") == 0) {
        StatusCode status = ST_OK;
        int color = 0;
        if (!ops_filter_color(engine, parsed->args[0], &color, &status)) {
            main_error(st_code_name(status));
        } else {
            CellPos positions[MAX_CELLS];
            int count = srch_filter(&registry->board, color, positions, MAX_CELLS);
            met_print_filter(color, positions, count);
        }
        return 0;
    }
    if (strcmp(command, "BOARD") == 0) {
        if (!reg_has_game(registry)) {
            main_error("NO_GAME");
        } else {
            met_print_board(registry);
        }
        return 0;
    }
    if (strcmp(command, "STATS") == 0) {
        if (!reg_has_game(registry)) {
            main_error("NO_GAME");
        } else {
            met_print_stats(registry);
        }
        return 0;
    }
    main_error("UNKNOWN_CMD");
    return 0;
}

int main(void) {
    Registry registry;
    Journal journal;
    Engine engine;
    char line[INPUT_CAP];
    int stop = 0;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        int arity;
        lex_parse_line(line, &parsed);
        if (parsed.blank) {
            continue;
        }
        if (parsed.status != ST_OK) {
            main_error(st_code_name(parsed.status));
            continue;
        }
        arity = lex_command_arity(parsed.command);
        if (arity >= 0 && parsed.nargs != (size_t)arity) {
            main_error("SYNTAX");
            continue;
        }
        stop = handle_command(&parsed, &registry, &engine);
    }
    jrn_free(&journal);
    return 0;
}
