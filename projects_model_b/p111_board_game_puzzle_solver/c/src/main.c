#include "common.h"

static StatusCode dispatch(Engine *engine, const LexLine *line,
                           bool *stop, FILE *out) {
    if (strcmp(line->command, "QUIT") == 0 ||
        strcmp(line->command, "EXIT") == 0) {
        StatusCode status = lex_reject_args(line);
        if (status == ST_OK) {
            *stop = true;
        }
        return status;
    }
    if (strcmp(line->command, "INIT") == 0) {
        return ops_init(engine, line, out);
    }
    if (strcmp(line->command, "ADD") == 0) {
        return ops_add(engine, line, out);
    }
    if (strcmp(line->command, "PLAY") == 0) {
        return ops_play(engine, line, out);
    }
    if (strcmp(line->command, "UNDO") == 0) {
        return ops_undo(engine, line, out);
    }
    if (strcmp(line->command, "EVAL") == 0) {
        return ops_eval(engine, line, out);
    }
    if (strcmp(line->command, "QUERY") == 0) {
        return ops_query(engine, line, out);
    }
    if (strcmp(line->command, "STATS") == 0) {
        return ops_stats(engine, line, out);
    }
    return ST_UNKNOWN;
}

int main(void) {
    Engine engine;
    char input[MAX_LINE];
    bool stop = false;
    memset(&engine, 0, sizeof(engine));
    engine.registry.rows = 0;
    while (!stop && fgets(input, sizeof(input), stdin) != NULL) {
        LexLine line;
        bool blank = false;
        StatusCode status = lex_parse(input, &line, &blank);
        if (status != ST_OK) {
            fprintf(stdout, "ERR %s\n", st_text(status));
            continue;
        }
        if (blank) {
            continue;
        }
        status = dispatch(&engine, &line, &stop, stdout);
        if (status != ST_OK) {
            fprintf(stdout, "ERR %s\n", st_text(status));
        }
    }
    return 0;
}
