#include "common.h"

static const char *ec_name(ErrorCode code) {
    switch (code) {
        case EC_SYNTAX:
            return "SYNTAX";
        case EC_TYPE:
            return "TYPE";
        case EC_ARG:
            return "ARG";
        case EC_RANGE:
            return "RANGE";
        case EC_DUP:
            return "DUP";
        case EC_NOT_FOUND:
            return "NOT_FOUND";
        case EC_STATE:
            return "STATE";
        default:
            return "SYNTAX";
    }
}

static void print_error(ErrorCode code) {
    printf("ERR %s\n", ec_name(code));
}

static ErrorCode run_command(const TokenList *tokens, OperationEngine *engine) {
    char canvas_id[ID_CAP];
    char image_id[ID_CAP];
    char field[FIELD_CAP];
    ErrorCode status = lex_command(tokens->items[0]);
    if (status != EC_NONE) {
        return status;
    }
    const char *command = tokens->items[0];
    if (strcmp(command, "CREATE") == 0) {
        status = lex_arity(tokens->count, 5);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_id(tokens->items[1], canvas_id);
        if (status != EC_NONE) {
            return status;
        }
        int width = 0;
        int height = 0;
        int background = 0;
        status = lex_uint(tokens->items[2], MAX_SIDE, &width);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_uint(tokens->items[3], MAX_SIDE, &height);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_uint(tokens->items[4], MAX_COLOR, &background);
        if (status != EC_NONE) {
            return status;
        }
        status = ops_create(engine, canvas_id, width, height, background);
        if (status == EC_NONE) {
            met_print_create(canvas_id, width, height, background);
        }
        return status;
    }
    if (strcmp(command, "PLACE") == 0) {
        status = lex_arity(tokens->count, 7);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_id(tokens->items[1], canvas_id);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_id(tokens->items[2], image_id);
        if (status != EC_NONE) {
            return status;
        }
        int x = 0;
        int y = 0;
        int w = 0;
        int h = 0;
        status = lex_uint(tokens->items[3], MAX_SIDE, &x);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_uint(tokens->items[4], MAX_SIDE, &y);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_uint(tokens->items[5], MAX_SIDE, &w);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_uint(tokens->items[6], MAX_SIDE, &h);
        if (status != EC_NONE) {
            return status;
        }
        status = ops_place(engine, canvas_id, image_id, x, y, w, h);
        if (status == EC_NONE) {
            Placement display;
            memset(&display, 0, sizeof(display));
            snprintf(display.image_id, ID_CAP, "%s", image_id);
            display.x = x;
            display.y = y;
            display.w = w;
            display.h = h;
            met_print_place(canvas_id, &display);
        }
        return status;
    }
    if (strcmp(command, "ADJUST") == 0) {
        status = lex_arity(tokens->count, 5);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_id(tokens->items[1], canvas_id);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_id(tokens->items[2], image_id);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_field(tokens->items[3], field);
        if (status != EC_NONE) {
            return status;
        }
        int maximum = MAX_SIDE;
        if (strcmp(field, "rotation") == 0) {
            maximum = 270;
        } else if (strcmp(field, "border") == 0) {
            maximum = MAX_BORDER;
        }
        int value = 0;
        status = lex_uint(tokens->items[4], maximum, &value);
        if (status != EC_NONE) {
            return status;
        }
        status = ops_adjust(engine, canvas_id, image_id, field, value);
        if (status == EC_NONE) {
            met_print_adjust(canvas_id, image_id, field, value);
        }
        return status;
    }
    if (strcmp(command, "REMOVE") == 0) {
        status = lex_arity(tokens->count, 3);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_id(tokens->items[1], canvas_id);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_id(tokens->items[2], image_id);
        if (status != EC_NONE) {
            return status;
        }
        status = ops_remove(engine, canvas_id, image_id);
        if (status == EC_NONE) {
            printf("OK REMOVE %s %s\n", canvas_id, image_id);
        }
        return status;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        status = lex_arity(tokens->count, 3);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_id(tokens->items[1], canvas_id);
        if (status != EC_NONE) {
            return status;
        }
        int steps = 0;
        int count = 0;
        status = lex_uint(tokens->items[2], MAX_STEPS, &steps);
        if (status != EC_NONE) {
            return status;
        }
        status = ops_rollback(engine, canvas_id, steps, &count);
        if (status == EC_NONE) {
            printf("OK ROLLBACK %s steps=%d images=%d\n", canvas_id, steps, count);
        }
        return status;
    }
    if (strcmp(command, "FILTER") == 0) {
        if (tokens->count < 2) {
            return EC_SYNTAX;
        }
        status = lex_id(tokens->items[1], canvas_id);
        if (status != EC_NONE) {
            return status;
        }
        Canvas *canvas = NULL;
        status = reg_canvas(engine->registry, canvas_id, &canvas);
        if (status != EC_NONE) {
            return status;
        }
        FilterSpec spec;
        status = srch_parse(tokens, &spec);
        if (status != EC_NONE) {
            return status;
        }
        const Placement **chosen = NULL;
        int chosen_count = 0;
        status = srch_select(canvas, &spec, &chosen, &chosen_count);
        if (status != EC_NONE) {
            return status;
        }
        printf("COUNT %d\n", chosen_count);
        for (int index = 0; index < chosen_count; index++) {
            met_print_item(chosen[index]);
        }
        free(chosen);
        return EC_NONE;
    }
    if (strcmp(command, "REPORT") == 0) {
        status = lex_arity(tokens->count, 2);
        if (status != EC_NONE) {
            return status;
        }
        status = lex_id(tokens->items[1], canvas_id);
        if (status != EC_NONE) {
            return status;
        }
        Canvas *canvas = NULL;
        status = reg_canvas(engine->registry, canvas_id, &canvas);
        if (status != EC_NONE) {
            return status;
        }
        ReportStats stats;
        status = met_calculate(canvas, &stats);
        if (status == EC_NONE) {
            met_print_report(canvas_id, &stats, canvas->background);
        }
        return status;
    }
    return EC_SYNTAX;
}

int main(void) {
    Registry registry;
    memset(&registry, 0, sizeof(registry));
    OperationEngine engine;
    ops_init(&engine, &registry);
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        TokenList tokens;
        ErrorCode status = lex_tokenize(line, &tokens);
        if (status != EC_NONE) {
            print_error(status);
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.items[0], "EXIT") == 0 || strcmp(tokens.items[0], "QUIT") == 0) {
            if (tokens.count == 1) {
                break;
            }
            print_error(EC_SYNTAX);
            continue;
        }
        status = run_command(&tokens, &engine);
        if (status != EC_NONE) {
            print_error(status);
        }
    }
    return 0;
}
