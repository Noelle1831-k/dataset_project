#include "common.h"

static const char *status_text(StatusCode status)
{
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_FULL: return "FULL";
        case ST_EMPTY: return "EMPTY";
        default: return "OK";
    }
}

static void print_error(const char *code)
{
    printf("ERR %s\n", code);
}

static bool run_query(OperationEngine *engine, const LexDecoded *command)
{
    const char *name = command->name;
    if (strcmp(name, "REPORT") == 0) {
        char line[256];
        met_report(&engine->repo, line, sizeof(line));
        printf("%s\n", line);
        return true;
    }
    if (strcmp(name, "FILTER") == 0) {
        ShapeList selected;
        int64_t total = 0;
        int64_t limit = 512;
        if (!dom_valid_kind(command->argv[0])) {
            print_error("ARG");
            return true;
        }
        if (command->argc == 2 && !lex_parse_i64(command->argv[1], &limit)) {
            print_error("SYNTAX");
            return true;
        }
        if (limit < 1 || limit > 512) {
            print_error("ARG");
            return true;
        }
        srch_filter(&engine->repo, command->argv[0], (int)limit, &selected, &total);
        printf("COUNT %" PRId64 "\n", total);
        for (int index = 0; index < selected.count; ++index) {
            char line[192];
            dom_shape_line(&selected.items[index], line, sizeof(line));
            printf("%s\n", line);
        }
        return true;
    }
    if (strcmp(name, "LEADERBOARD") == 0) {
        ShapeList selected;
        int64_t count = 0;
        if (!lex_parse_i64(command->argv[0], &count)) {
            print_error("SYNTAX");
            return true;
        }
        if (count < 1 || count > 512) {
            print_error("ARG");
            return true;
        }
        srch_leaderboard(&engine->repo, (int)count, &selected);
        printf("TOP %d\n", selected.count);
        for (int index = 0; index < selected.count; ++index) {
            const Shape *shape = &selected.items[index];
            printf("RANK %d id=%" PRId64 " area=%" PRId64 " fill=%" PRId64 "\n",
                   index + 1, shape->id, dom_area(shape), shape->fill);
        }
        return true;
    }
    int64_t id = 0;
    if (!lex_parse_i64(command->argv[0], &id)) {
        print_error("SYNTAX");
    } else {
        const Shape *shape = reg_find_const(&engine->repo, id);
        if (shape == NULL) { print_error("NOT_FOUND"); }
        else {
            char line[192];
            dom_shape_line(shape, line, sizeof(line));
            printf("%s\n", line);
        }
    }
    return true;
}

static bool run_command(OperationEngine *engine, const LexDecoded *command)
{
    const char *name = command->name;
    if (strcmp(name, "EXIT") == 0 || strcmp(name, "QUIT") == 0) { return false; }
    if (strcmp(name, "DEFINE") == 0) {
        int64_t id, width, height, fill;
        if (!lex_parse_i64(command->argv[0], &id) ||
            !lex_parse_i64(command->argv[2], &width) ||
            !lex_parse_i64(command->argv[3], &height) ||
            !lex_parse_i64(command->argv[4], &fill)) {
            print_error("SYNTAX");
        } else {
            StatusCode status = ops_define(engine, id, command->argv[1], width, height, fill);
            if (status != ST_OK) { print_error(status_text(status)); }
            else {
                printf("OK DEFINE id=%" PRId64 " area=%" PRId64 "\n",
                       id, dom_area(reg_find(&engine->repo, id)));
            }
        }
        return true;
    }
    if (strcmp(name, "UPDATE") == 0) {
        int64_t id, value;
        if (!lex_parse_i64(command->argv[0], &id) ||
            !lex_parse_i64(command->argv[2], &value)) {
            print_error("SYNTAX");
        } else {
            StatusCode status = ops_update(engine, id, command->argv[1], value);
            if (status != ST_OK) { print_error(status_text(status)); }
            else {
                printf("OK UPDATE id=%" PRId64 " field=%s value=%" PRId64
                       " area=%" PRId64 "\n", id, command->argv[1], value,
                       dom_area(reg_find(&engine->repo, id)));
            }
        }
        return true;
    }
    if (strcmp(name, "REMOVE") == 0) {
        int64_t id;
        if (!lex_parse_i64(command->argv[0], &id)) { print_error("SYNTAX"); }
        else {
            StatusCode status = ops_remove(engine, id);
            if (status == ST_OK) { printf("OK REMOVE id=%" PRId64 "\n", id); }
            else { print_error(status_text(status)); }
        }
        return true;
    }
    if (strcmp(name, "ROLLBACK") == 0) {
        int64_t steps = 1;
        if (command->argc == 1 && !lex_parse_i64(command->argv[0], &steps)) {
            print_error("SYNTAX");
        } else if (steps < 1 || steps > 8) {
            print_error("ARG");
        } else {
            StatusCode status = ops_rollback(engine, (int)steps);
            if (status == ST_OK) { printf("OK ROLLBACK steps=%" PRId64 "\n", steps); }
            else { print_error(status_text(status)); }
        }
        return true;
    }
    if (strcmp(name, "FILTER") == 0 || strcmp(name, "LEADERBOARD") == 0 ||
        strcmp(name, "REPORT") == 0 || strcmp(name, "INSPECT") == 0) {
        return run_query(engine, command);
    }
    print_error("UNKNOWN_CMD");
    return true;
}

int main(void)
{
    OperationEngine *engine;
    char line[MAX_LINE_LEN];
    engine = (OperationEngine *)calloc(1, sizeof(OperationEngine));
    if (engine == NULL) { return 1; }
    ops_engine_init(engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexDecoded command;
        if (!lex_decode(line, &command)) {
            print_error("SYNTAX");
            continue;
        }
        if (command.name[0] == '\0') { continue; }
        if (!run_command(engine, &command)) { break; }
    }
    free(engine);
    return 0;
}
