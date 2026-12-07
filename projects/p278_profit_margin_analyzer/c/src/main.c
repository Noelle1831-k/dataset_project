#include "app.h"

void dispatch_line(Store *store, History *history, const char *line, FILE *out) {
    char buffer[8192];
    snprintf(buffer, sizeof(buffer), "%s", line);
    ParsedCommand parsed = parse_command(buffer);
    if (parsed.argc == 0) {
        return;
    }
    char **args = parsed.argc > 1 ? &parsed.argv[1] : NULL;
    int argc = parsed.argc - 1;
    if (strcmp(parsed.argv[0], "ADD") == 0) {
        add_product(store, history, args, argc, out);
        return;
    }
    if (strcmp(parsed.argv[0], "UPDATE") == 0) {
        update_product(store, history, args, argc, out);
        return;
    }
    if (strcmp(parsed.argv[0], "DELETE") == 0) {
        delete_product(store, history, args, argc, out);
        return;
    }
    if (strcmp(parsed.argv[0], "UNDO") == 0) {
        if (argc != 0) {
            fprintf(out, "ERR ARGS\n");
            return;
        }
        perform_undo(store, history, out);
        return;
    }
    if (strcmp(parsed.argv[0], "LIST") == 0) {
        if (argc > 1) {
            fprintf(out, "ERR ARGS\n");
            return;
        }
        const char *category = argc == 1 ? args[0] : "";
        if (category[0] != '\0' && !valid_category(category)) {
            fprintf(out, "ERR ARGS\n");
            return;
        }
        list_products(store, category, out);
        return;
    }
    if (strcmp(parsed.argv[0], "RANK") == 0) {
        if (argc != 1 && argc != 2) {
            fprintf(out, "ERR ARGS\n");
            return;
        }
        long long limit = 0;
        if (!parse_positive_int(args[0], &limit)) {
            fprintf(out, "ERR ARGS\n");
            return;
        }
        const char *category = argc == 2 ? args[1] : "";
        if (category[0] != '\0' && !valid_category(category)) {
            fprintf(out, "ERR ARGS\n");
            return;
        }
        rank_lines(store, category, limit, out);
        return;
    }
    if (strcmp(parsed.argv[0], "REPORT") == 0) {
        if (argc > 1) {
            fprintf(out, "ERR ARGS\n");
            return;
        }
        const char *category = argc == 1 ? args[0] : "";
        if (category[0] != '\0' && !valid_category(category)) {
            fprintf(out, "ERR ARGS\n");
            return;
        }
        report_lines(store, category, out);
        return;
    }
    fprintf(out, "ERR CMD\n");
}

int run_cli(FILE *input, FILE *output) {
    Store store;
    History history;
    if (!store_init(&store) || !history_init(&history, 256)) {
        store_free(&store);
        history_free(&history);
        return 1;
    }
    char line[8192];
    while (fgets(line, sizeof(line), input) != NULL) {
        char control[8192];
        snprintf(control, sizeof(control), "%s", line);
        ParsedCommand parsed = parse_command(control);
        if (parsed.argc == 0) {
            continue;
        }
        if (strcmp(parsed.argv[0], "QUIT") == 0) {
            if (parsed.argc > 1) {
                fprintf(output, "ERR ARGS\n");
                continue;
            }
            break;
        }
        dispatch_line(&store, &history, line, output);
    }
    history_free(&history);
    store_free(&store);
    return 0;
}

int main(void) {
    return run_cli(stdin, stdout);
}
