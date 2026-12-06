#include "app.h"

static App app;
static char output[OUTPUT_CAP];

static void dispatch(char tokens[][TOKEN_LEN], int count) {
    const char *command = tokens[0];
    int argc = count - 1;
    if (strcmp(command, "ADD") == 0) {
        cmd_add(&app.state, &app.history, tokens + 1, argc, output, OUTPUT_CAP);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        cmd_update(&app.state, &app.history, tokens + 1, argc, output, OUTPUT_CAP);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        cmd_delete(&app.state, &app.history, tokens + 1, argc, output, OUTPUT_CAP);
        return;
    }
    if (strcmp(command, "BUDGET") == 0) {
        cmd_budget(&app.state, &app.history, tokens + 1, argc, output, OUTPUT_CAP);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (argc != 0) {
            snprintf(output, OUTPUT_CAP, "ERR SYNTAX");
            return;
        }
        if (!history_undo(&app.history, &app.state)) {
            snprintf(output, OUTPUT_CAP, "ERR NO_UNDO");
            return;
        }
        snprintf(output, OUTPUT_CAP, "OK UNDO %d", history_depth(&app.history));
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        cmd_query(&app.state, tokens + 1, argc, output, OUTPUT_CAP);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (argc != 0) {
            snprintf(output, OUTPUT_CAP, "ERR SYNTAX");
            return;
        }
        build_report(&app.state, output, OUTPUT_CAP);
        return;
    }
    snprintf(output, OUTPUT_CAP, "ERR CMD");
}

int main(void) {
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(tokens, count);
        printf("%s\n", output);
    }
    return 0;
}
