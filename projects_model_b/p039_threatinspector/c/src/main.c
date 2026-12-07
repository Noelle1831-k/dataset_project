#include "common.h"

static void print_output(const Output *out) {
    for (int i = 0; i < out->count; i += 1) {
        fputs(out->lines[i], stdout);
        fputc('\n', stdout);
    }
}

int main(void) {
    OperationEngine engine;
    ops_init(&engine);
    char input[2048];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        ParsedLine parsed;
        StatusCode status = lex_parse_line(input, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
            continue;
        }
        if (parsed.blank) continue;

        Output out;
        out.count = 0;
        char message[MAX_OUTPUT_COL];
        bool stop = false;
        const char *command = parsed.command;
        if (strcmp(command, "REGISTER") == 0) {
            status = ops_register(&engine, &parsed, message, sizeof(message));
            if (status == ST_OK) met_output_add(&out, message);
        } else if (strcmp(command, "UPDATE") == 0) {
            status = ops_update(&engine, &parsed, message, sizeof(message));
            if (status == ST_OK) met_output_add(&out, message);
        } else if (strcmp(command, "REMOVE") == 0) {
            status = ops_remove(&engine, &parsed, message, sizeof(message));
            if (status == ST_OK) met_output_add(&out, message);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            status = ops_rollback(&engine, &parsed, message, sizeof(message));
            if (status == ST_OK) met_output_add(&out, message);
        } else if (strcmp(command, "FILTER") == 0) {
            status = srch_filter(&engine.registry, &parsed, &out);
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            status = srch_leaderboard(&engine.registry, &parsed, &out);
        } else if (strcmp(command, "REPORT") == 0) {
            status = lex_enforce_arity(command, &parsed);
            if (status == ST_OK) status = met_render(&engine.registry, &out);
        } else if (strcmp(command, "EXIT") == 0
                || strcmp(command, "QUIT") == 0) {
            status = lex_enforce_arity(command, &parsed);
            if (status == ST_OK) stop = true;
        } else {
            status = ST_UNKNOWN;
        }

        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
            continue;
        }
        print_output(&out);
        if (stop) break;
    }
    jrn_destroy(&engine.journal);
    return 0;
}
