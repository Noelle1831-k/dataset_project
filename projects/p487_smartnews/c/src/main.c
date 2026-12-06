#include "app.h"

static void handle_recommend(Catalog *catalog, char **args, int argc, char *out, size_t out_size) {
    if (argc != 2) {
        snprintf(out, out_size, "ERR ARGS REC");
        return;
    }
    if (!is_identifier(args[0])) {
        snprintf(out, out_size, "ERR ARG REC");
        return;
    }
    long long limit = 0;
    if (!parse_integer(args[1], &limit)) {
        snprintf(out, out_size, "ERR ARG REC");
        return;
    }
    if (limit < 1 || limit > 50) {
        snprintf(out, out_size, "ERR RANGE k");
        return;
    }
    recommend(catalog, args[0], (int)limit, out, out_size);
}

static void handle_list(Catalog *catalog, char **args, int argc, char *out, size_t out_size) {
    if (argc != 1) {
        snprintf(out, out_size, "ERR ARGS LIST");
        return;
    }
    if (!is_identifier(args[0])) {
        snprintf(out, out_size, "ERR ARG LIST");
        return;
    }
    list_topic(catalog, args[0], out, out_size);
}

int main(void) {
    Catalog catalog;
    store_init(&catalog);
    History hist;
    history_init(&hist);
    char line[INPUT_MAX];
    char out[OUT_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_MAX];
        int count = tokenize_line(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        char command[ID_MAX + 1];
        upper_copy(tokens[0], command);
        int argc = count - 1;
        char **args = tokens + 1;
        int quit = 0;
        out[0] = '\0';
        if (strcmp(command, "ADD") == 0) {
            history_push(&hist, &catalog, command);
            cmd_add(&catalog, args, argc, out, sizeof(out));
            if (strncmp(out, "OK ", 3) != 0) {
                history_abort(&hist);
            }
        } else if (strcmp(command, "DEL") == 0) {
            history_push(&hist, &catalog, command);
            cmd_del(&catalog, args, argc, out, sizeof(out));
            if (strncmp(out, "OK ", 3) != 0) {
                history_abort(&hist);
            }
        } else if (strcmp(command, "PREF") == 0) {
            history_push(&hist, &catalog, command);
            cmd_pref(&catalog, args, argc, out, sizeof(out));
            if (strncmp(out, "OK ", 3) != 0) {
                history_abort(&hist);
            }
        } else if (strcmp(command, "TOUCH") == 0) {
            history_push(&hist, &catalog, command);
            cmd_touch(&catalog, args, argc, out, sizeof(out));
            if (strncmp(out, "OK ", 3) != 0) {
                history_abort(&hist);
            }
        } else if (strcmp(command, "TICK") == 0) {
            history_push(&hist, &catalog, command);
            cmd_tick(&catalog, args, argc, out, sizeof(out));
            if (strncmp(out, "OK ", 3) != 0) {
                history_abort(&hist);
            }
        } else if (strcmp(command, "REC") == 0) {
            handle_recommend(&catalog, args, argc, out, sizeof(out));
        } else if (strcmp(command, "LIST") == 0) {
            handle_list(&catalog, args, argc, out, sizeof(out));
        } else if (strcmp(command, "STATS") == 0) {
            if (argc != 0) {
                snprintf(out, sizeof(out), "ERR ARGS STATS");
            } else {
                format_stats(&catalog, out, sizeof(out));
            }
        } else if (strcmp(command, "UNDO") == 0) {
            if (argc != 0) {
                snprintf(out, sizeof(out), "ERR ARGS UNDO");
            } else {
                history_undo(&hist, &catalog, out, sizeof(out));
            }
        } else if (strcmp(command, "QUIT") == 0) {
            quit = 1;
        } else {
            snprintf(out, sizeof(out), "ERR CMD %s", command);
        }
        if (quit) {
            break;
        }
        printf("%s\n", out);
    }
    history_free(&hist);
    return 0;
}
