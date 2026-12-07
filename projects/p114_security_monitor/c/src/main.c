#include "app.h"

int dispatch(Engine *engine, const Tokens *tokens) {
    const char *command = tokens->text[0];
    if (strcmp(command, "EVENT") == 0) {
        cmd_event(engine, tokens);
    } else if (strcmp(command, "RULE") == 0) {
        cmd_rule(engine, tokens);
    } else if (strcmp(command, "SCAN") == 0) {
        cmd_scan(engine, tokens);
    } else if (strcmp(command, "ACK") == 0) {
        cmd_ack(engine, tokens);
    } else if (strcmp(command, "LIST") == 0) {
        cmd_list(engine, tokens);
    } else if (strcmp(command, "RANK") == 0) {
        cmd_rank(engine, tokens);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(engine, tokens);
    } else if (strcmp(command, "UNDO") == 0) {
        const char *action = NULL;
        if (tokens->count != 1) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        action = undo_last(engine);
        if (action == NULL) {
            printf("ERR EMPTY\n");
        } else {
            printf("OK UNDO %s\n", action);
        }
    } else if (strcmp(command, "QUIT") == 0) {
        if (tokens->count != 1) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        return 1;
    } else {
        printf("ERR UNKNOWN\n");
    }
    return 0;
}

int run_stream(FILE *input) {
    char line[1024];
    Tokens tokens;
    Engine *engine = (Engine *)malloc(sizeof(Engine));
    int stop = 0;
    if (engine == NULL) {
        return 1;
    }
    engine_init(engine);
    while (fgets(line, sizeof(line), input) != NULL) {
        if (tokenize_line(line, &tokens) == 0) {
            continue;
        }
        stop = dispatch(engine, &tokens);
        if (stop) {
            break;
        }
    }
    free(engine);
    return 0;
}

int main(void) {
    return run_stream(stdin);
}
