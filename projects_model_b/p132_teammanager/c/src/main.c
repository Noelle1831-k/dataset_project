#include "common.h"

int main(void) {
    Engine *engine = (Engine *)calloc(1, sizeof(Engine));
    if (engine == NULL) {
        return 1;
    }
    char line[TM_MAX_LINE + 1];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (lex_is_blank(line)) {
            continue;
        }
        Command command;
        StatusCode status = lex_parse(line, &command);
        if (status != ST_OK) {
            printf("ERR %s\n", dom_status_code(status));
            continue;
        }
        if (strcmp(command.name, "EXIT") == 0) {
            if (command.count > 0) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            break;
        }
        Output output;
        memset(&output, 0, sizeof(output));
        if (strcmp(command.name, "INIT") == 0) {
            status = ops_init(engine, &command, &output);
        } else if (strcmp(command.name, "SIGN") == 0) {
            status = ops_sign(engine, &command, &output);
        } else if (strcmp(command.name, "TRAIN") == 0) {
            status = ops_train(engine, &command, &output);
        } else if (strcmp(command.name, "MATCH") == 0) {
            status = ops_match(engine, &command, &output);
        } else if (strcmp(command.name, "ROLLBACK") == 0) {
            status = ops_rollback(engine, &command, &output);
        } else if (strcmp(command.name, "REPORT") == 0) {
            if (!engine->state.initialized) {
                status = ST_NO_INIT;
            } else {
                status = met_report(&engine->state, &command, &output);
            }
        } else {
            status = ST_UNKNOWN;
        }
        if (status == ST_OK) {
            for (int index = 0; index < output.count; ++index) {
                printf("%s\n", output.lines[index]);
            }
        } else {
            printf("ERR %s\n", dom_status_code(status));
        }
    }
    free(engine);
    return 0;
}
