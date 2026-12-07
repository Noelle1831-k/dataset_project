#include "common.h"

static void emit_error(LineList *out, StatusCode status)
{
    lines_pushf(out, "ERR %s", status_name(status));
}

static StatusCode reject_args(const Args *args)
{
    return args_only(args, NULL, 0);
}

static StatusCode dispatch(Engine *engine, const ParsedLine *line,
                           LineList *out, bool *running)
{
    const char *command = line->command;
    const Args *args = &line->args;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        StatusCode status = reject_args(args);
        if (status == ST_OK) {
            *running = false;
        }
        return status;
    }
    if (strcmp(command, "INIT") == 0) {
        return ops_init(engine, args, out);
    }
    if (!reg_initialized(engine->reg)) {
        return ST_STATE;
    }
    if (strcmp(command, "DEVELOP") == 0) {
        return ops_develop(engine, args, out);
    }
    if (strcmp(command, "MARCH") == 0) {
        return ops_march(engine, args, out);
    }
    if (strcmp(command, "STEP") == 0) {
        return ops_step(engine, args, out);
    }
    if (strcmp(command, "UNDO") == 0) {
        return ops_undo(engine, args, out);
    }
    if (strcmp(command, "FILTER") == 0) {
        return srch_render(&engine->reg->state, args, out);
    }
    if (strcmp(command, "REPORT") == 0) {
        StatusCode status = reject_args(args);
        if (status == ST_OK) {
            return met_report(&engine->reg->state, out);
        }
        return status;
    }
    return ST_UNKNOWN;
}

static bool read_long_tail(char *line)
{
    if (strchr(line, '\n') != NULL || feof(stdin)) {
        return false;
    }
    int ch;
    while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
        /* Discard the remainder of an overlong physical line. */
    }
    return true;
}

int main(void)
{
    Registry registry;
    JournalLog journal;
    Engine engine;
    LineList output;
    memset(&registry, 0, sizeof(registry));
    jrn_init(&journal);
    engine.reg = &registry;
    engine.journal = &journal;
    lines_init(&output);
    bool running = true;
    char buffer[MAX_LINE + 2];
    while (running && fgets(buffer, sizeof(buffer), stdin) != NULL) {
        bool overlong = read_long_tail(buffer);
        ParsedLine parsed;
        StatusCode status;
        if (overlong) {
            status = ST_SYNTAX;
        } else {
            status = lex_parse_line(buffer, &parsed);
        }
        if (status != ST_OK) {
            emit_error(&output, status);
            continue;
        }
        if (parsed.blank) {
            continue;
        }
        status = dispatch(&engine, &parsed, &output, &running);
        if (status != ST_OK) {
            emit_error(&output, status);
        }
    }
    for (int i = 0; i < output.count; ++i) {
        printf("%s\n", output.items[i]);
    }
    lines_free(&output);
    return 0;
}
