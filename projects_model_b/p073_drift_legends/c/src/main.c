#include "common.h"

static void error_arg(void) {
    printf("ERR ARG\n");
}

static void error_bad(void) {
    printf("ERR BAD_ARG\n");
}

static void handle_query(Engine *engine, const InputLine *input) {
    if (strcmp(input->command, "FILTER") == 0) {
        static const char *const wanted[] = {"car", "min_score"};
        FieldSet fields;
        if (!lex_fields(input, &fields) || !lex_exact(&fields, wanted, 2)) {
            error_arg();
            return;
        }
        int64_t minimum = 0;
        const char *car = lex_field(&fields, "car");
        if (!lex_parse_int(lex_field(&fields, "min_score"), 0, 1000000, &minimum) ||
            (strcmp(car, "all") != 0 && !dom_valid_car(car))) {
            error_bad();
            return;
        }
        Run *rows = engine->registry.count > 0
            ? malloc(sizeof(Run) * (size_t)engine->registry.count) : NULL;
        if (rows == NULL && engine->registry.count > 0) {
            error_bad();
            return;
        }
        int found = srch_filter(engine->registry.runs, engine->registry.count,
                                car, minimum, rows);
        met_filter(rows, found);
        free(rows);
        return;
    }
    if (strcmp(input->command, "LEADERBOARD") == 0) {
        static const char *const wanted[] = {"top"};
        FieldSet fields;
        if (!lex_fields(input, &fields) || !lex_exact(&fields, wanted, 1)) {
            error_arg();
            return;
        }
        int64_t top = 0;
        if (!lex_parse_int(lex_field(&fields, "top"), 1, 20, &top)) {
            error_bad();
            return;
        }
        Run *rows = engine->registry.count > 0
            ? malloc(sizeof(Run) * (size_t)engine->registry.count) : NULL;
        if (rows == NULL && engine->registry.count > 0) {
            error_bad();
            return;
        }
        int shown = srch_top(engine->registry.runs, engine->registry.count, (int)top, rows);
        met_board(rows, shown);
        free(rows);
        return;
    }
    FieldSet fields;
    if (!lex_fields(input, &fields) || !lex_exact(&fields, NULL, 0)) {
        error_arg();
        return;
    }
    met_report(engine->registry.runs, engine->registry.count);
}

int main(void) {
    Engine engine;
    ops_init(&engine);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        InputLine input;
        if (!lex_split(line, &input)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (input.blank) {
            continue;
        }
        if (strcmp(input.command, "EXIT") == 0 || strcmp(input.command, "QUIT") == 0) {
            break;
        }
        if (strcmp(input.command, "REGISTER") == 0) {
            ops_register(&engine, &input);
        } else if (strcmp(input.command, "UPDATE") == 0) {
            ops_update(&engine, &input);
        } else if (strcmp(input.command, "REMOVE") == 0) {
            ops_remove(&engine, &input);
        } else if (strcmp(input.command, "ROLLBACK") == 0) {
            ops_rollback(&engine, &input);
        } else if (strcmp(input.command, "FILTER") == 0 ||
                   strcmp(input.command, "LEADERBOARD") == 0 ||
                   strcmp(input.command, "REPORT") == 0) {
            handle_query(&engine, &input);
        } else {
            printf("ERR CMD\n");
        }
    }
    ops_free(&engine);
    return 0;
}
