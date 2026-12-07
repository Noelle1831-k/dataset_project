#include "app.h"
#include <ctype.h>

static int split_line(char *line, char **tokens, int max)
{
    char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < max) {
            tokens[count] = cursor;
        }
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

static void run_list(Store *store, char **args, int nargs)
{
    Route **selected = NULL;
    char line[512];
    const char *error = NULL;
    int limit = 0;
    int count = 0;
    int used = 0;
    if (nargs != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!mode_ok(args[0])) {
        printf("ERR MODE\n");
        return;
    }
    if (!parse_bounded(args[1], 0, SCORE_CAP, &limit, &error)) {
        printf("ERR %s\n", error);
        return;
    }
    count = store_count(store);
    selected = (Route **)malloc(sizeof(Route *) * (size_t)(count > 0 ? count : 1));
    if (selected == NULL) {
        return;
    }
    used = select_routes(store, args[0], limit, selected, count);
    for (int i = 0; i < used; i++) {
        format_route(selected[i], line, 512);
        printf("%s\n", line);
    }
    free(selected);
}

static void run_rank(Store *store, char **args, int nargs)
{
    Route **ranked = NULL;
    const char *error = NULL;
    int limit = 0;
    int count = 0;
    int used = 0;
    if (nargs != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!mode_ok(args[0])) {
        printf("ERR MODE\n");
        return;
    }
    if (!parse_bounded(args[1], 1, 100, &limit, &error)) {
        printf("ERR %s\n", error);
        return;
    }
    count = store_count(store);
    ranked = (Route **)malloc(sizeof(Route *) * (size_t)(count > 0 ? count : 1));
    if (ranked == NULL) {
        return;
    }
    used = top_routes(store, args[0], limit, ranked, count);
    for (int i = 0; i < used; i++) {
        printf("RANK %d %s %d\n", i + 1, ranked[i]->id,
               compute_score(ranked[i]));
    }
    free(ranked);
}

static void dispatch(Store *store, History *history, char **tokens, int total)
{
    char command[16];
    char message[LABEL_MAX + 64];
    char label[LABEL_MAX];
    int nargs = total - 1;
    upper_copy(command, tokens[0], 16);
    if (strcmp(command, "ADDROUTE") == 0) {
        add_route(store, history, tokens + 1, nargs, message,
                  (int)sizeof(message));
        printf("%s\n", message);
    } else if (strcmp(command, "UPDROUTE") == 0) {
        update_route(store, history, tokens + 1, nargs, message,
                     (int)sizeof(message));
        printf("%s\n", message);
    } else if (strcmp(command, "DELROUTE") == 0) {
        delete_route(store, history, tokens + 1, nargs, message,
                     (int)sizeof(message));
        printf("%s\n", message);
    } else if (strcmp(command, "LIST") == 0) {
        run_list(store, tokens + 1, nargs);
    } else if (strcmp(command, "RANK") == 0) {
        run_rank(store, tokens + 1, nargs);
    } else if (strcmp(command, "STATS") == 0) {
        if (nargs != 1) {
            printf("ERR SYNTAX\n");
        } else if (!mode_ok(tokens[1])) {
            printf("ERR MODE\n");
        } else {
            stats_line(store, tokens[1], message, (int)sizeof(message));
            printf("%s\n", message);
        }
    } else if (strcmp(command, "UNDO") == 0) {
        if (nargs != 0) {
            printf("ERR SYNTAX\n");
        } else if (!history_undo(history, store, label, LABEL_MAX)) {
            printf("ERR UNDO_EMPTY\n");
        } else {
            printf("OK UNDO %s\n", label);
        }
    } else {
        printf("ERR CMD\n");
    }
}

int main(void)
{
    Store store;
    History history;
    char line[8192];
    char head[16];
    store_init(&store);
    history_init(&history, HISTORY_LIMIT);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *tokens[16];
        int count = split_line(line, tokens, 16);
        if (count == 0) {
            continue;
        }
        upper_copy(head, tokens[0], 16);
        if (strcmp(head, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
