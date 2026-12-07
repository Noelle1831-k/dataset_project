#include "app.h"

static void upper_text(char *text) {
    for (int index = 0; text[index] != '\0'; index += 1) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

int app_dispatch(Store *store, History *history, char tokens[][APP_TOKEN_MAX], int count,
                 char lines[][APP_LINE_MAX], int max_lines) {
    if (count <= 0 || max_lines <= 0) {
        return 0;
    }
    char command[APP_TOKEN_MAX];
    snprintf(command, sizeof(command), "%s", tokens[0]);
    upper_text(command);
    char (*args)[APP_TOKEN_MAX] = tokens + 1;
    int arg_count = count - 1;
    if (strcmp(command, "ADD") == 0) {
        app_add_file(store, history, args, arg_count, lines[0]);
        return 1;
    }
    if (strcmp(command, "UPDATE") == 0) {
        app_update_file(store, history, args, arg_count, lines[0]);
        return 1;
    }
    if (strcmp(command, "DEL") == 0) {
        app_delete_file(store, history, args, arg_count, lines[0]);
        return 1;
    }
    if (strcmp(command, "CHECK") == 0) {
        if (arg_count != 1) {
            snprintf(lines[0], APP_LINE_MAX, "ERR PARSE");
            return 1;
        }
        if (!app_valid_id(args[0])) {
            snprintf(lines[0], APP_LINE_MAX, "ERR ARG");
            return 1;
        }
        CodeFile *record = app_store_get(store, args[0]);
        if (record == NULL) {
            snprintf(lines[0], APP_LINE_MAX, "ERR NOTFOUND");
            return 1;
        }
        Evaluation evaluation = app_evaluate(record);
        snprintf(lines[0], APP_LINE_MAX, "CHECK %s %d %c %d",
                 args[0], evaluation.score, evaluation.grade, evaluation.issues);
        return 1;
    }
    if (strcmp(command, "RANK") == 0) {
        if (arg_count != 3) {
            snprintf(lines[0], APP_LINE_MAX, "ERR PARSE");
            return 1;
        }
        char lang[5];
        int limit = 0;
        int minimum = 0;
        if (!app_parse_lang_filter(args[0], lang) ||
            !app_parse_int(args[1], 0, 1000, &limit) ||
            !app_parse_int(args[2], 0, 100, &minimum)) {
            snprintf(lines[0], APP_LINE_MAX, "ERR ARG");
            return 1;
        }
        return app_ranking_lines(store, lang, limit, minimum, lines, max_lines);
    }
    if (strcmp(command, "STATS") == 0) {
        if (arg_count != 1) {
            snprintf(lines[0], APP_LINE_MAX, "ERR PARSE");
            return 1;
        }
        char lang[5];
        if (!app_parse_lang_filter(args[0], lang)) {
            snprintf(lines[0], APP_LINE_MAX, "ERR ARG");
            return 1;
        }
        app_statistics(store, lang, lines[0]);
        return 1;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (arg_count != 0) {
            snprintf(lines[0], APP_LINE_MAX, "ERR PARSE");
            return 1;
        }
        app_undo(store, history, lines[0]);
        return 1;
    }
    snprintf(lines[0], APP_LINE_MAX, "ERR PARSE");
    return 1;
}

int main(void) {
    Store store;
    History history;
    if (!app_store_init(&store, APP_MAX_RECORDS)) {
        return 0;
    }
    app_history_init(&history, APP_MAX_HISTORY);
    char line[APP_LINE_MAX * 2];
    char tokens[APP_MAX_TOKENS][APP_TOKEN_MAX];
    char lines[APP_MAX_LINES][APP_LINE_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = app_tokenize(line, tokens, APP_MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char head[APP_TOKEN_MAX];
        snprintf(head, sizeof(head), "%s", tokens[0]);
        upper_text(head);
        if (strcmp(head, "QUIT") == 0) {
            break;
        }
        int produced = app_dispatch(&store, &history, tokens, count, lines, APP_MAX_LINES);
        for (int index = 0; index < produced; index += 1) {
            printf("%s\n", lines[index]);
        }
    }
    app_history_free(&history);
    app_store_free(&store);
    return 0;
}
