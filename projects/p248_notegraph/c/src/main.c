#include "app.h"

static void uppercase(char *text) {
    size_t i = 0;
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}

static void dispatch(Graph *graph, History *history, char tokens[][TOKEN_LEN], int count) {
    char *cmd = tokens[0];
    uppercase(cmd);
    if (strcmp(cmd, "NODE") == 0) {
        cmd_node(graph, history, &tokens[1], count - 1);
        return;
    }
    if (strcmp(cmd, "EDGE") == 0) {
        cmd_edge(graph, history, &tokens[1], count - 1);
        return;
    }
    if (strcmp(cmd, "DELNODE") == 0) {
        cmd_delnode(graph, history, &tokens[1], count - 1);
        return;
    }
    if (strcmp(cmd, "DELEDGE") == 0) {
        cmd_deledge(graph, history, &tokens[1], count - 1);
        return;
    }
    if (strcmp(cmd, "PATH") == 0) {
        print_path(graph, &tokens[1], count - 1);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        print_top(graph, &tokens[1], count - 1);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        print_stats(graph, &tokens[1], count - 1);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (count - 1 != 0) {
            printf("ERR BAD_ARG\n");
            return;
        }
        history_undo(graph, history);
        return;
    }
    printf("ERR UNKNOWN_CMD\n");
}

int main(void) {
    Graph graph;
    History history;
    char line[MAX_LINE];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    memset(&graph, 0, sizeof(graph));
    history_init(&history);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        uppercase(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&graph, &history, tokens, count);
    }
    return 0;
}
