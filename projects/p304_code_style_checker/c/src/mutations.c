#include "app.h"

static bool parse_metrics(char args[][APP_TOKEN_MAX], int start, int metrics[5]) {
    const int lows[5] = {1, 0, 0, 0, 0};
    const int highs[5] = {100000, 16, 50, 100, 99};
    for (int index = 0; index < 5; index += 1) {
        if (!app_parse_int(args[start + index], lows[index], highs[index], &metrics[index])) {
            return false;
        }
    }
    return true;
}

void app_add_file(Store *store, History *history, char args[][APP_TOKEN_MAX], int arg_count, char *result) {
    if (arg_count != 7) {
        snprintf(result, APP_LINE_MAX, "ERR PARSE");
        return;
    }
    if (!app_valid_id(args[0])) {
        snprintf(result, APP_LINE_MAX, "ERR ARG");
        return;
    }
    char lang[5];
    int metrics[5];
    if (!app_parse_lang(args[1], lang) || !parse_metrics(args, 2, metrics)) {
        snprintf(result, APP_LINE_MAX, "ERR ARG");
        return;
    }
    if (app_store_contains(store, args[0])) {
        snprintf(result, APP_LINE_MAX, "ERR DUP");
        return;
    }
    CodeFile record;
    memset(&record, 0, sizeof(record));
    snprintf(record.file_id, sizeof(record.file_id), "%s", args[0]);
    snprintf(record.lang, sizeof(record.lang), "%s", lang);
    record.loc = metrics[0];
    record.indent = metrics[1];
    record.depth = metrics[2];
    record.docs = metrics[3];
    record.unused = metrics[4];
    if (!app_store_add(store, &record)) {
        snprintf(result, APP_LINE_MAX, "ERR CAP");
        return;
    }
    app_history_record(history, "add", args[0], NULL);
    snprintf(result, APP_LINE_MAX, "OK ADD %s", args[0]);
}

void app_update_file(Store *store, History *history, char args[][APP_TOKEN_MAX], int arg_count, char *result) {
    if (arg_count != 6) {
        snprintf(result, APP_LINE_MAX, "ERR PARSE");
        return;
    }
    if (!app_valid_id(args[0])) {
        snprintf(result, APP_LINE_MAX, "ERR ARG");
        return;
    }
    CodeFile *record = app_store_get(store, args[0]);
    if (record == NULL) {
        snprintf(result, APP_LINE_MAX, "ERR NOTFOUND");
        return;
    }
    int metrics[5];
    if (!parse_metrics(args, 1, metrics)) {
        snprintf(result, APP_LINE_MAX, "ERR ARG");
        return;
    }
    CodeFile before;
    app_code_copy(&before, record);
    record->loc = metrics[0];
    record->indent = metrics[1];
    record->depth = metrics[2];
    record->docs = metrics[3];
    record->unused = metrics[4];
    app_history_record(history, "update", args[0], &before);
    snprintf(result, APP_LINE_MAX, "OK UPDATE %s", args[0]);
}

void app_delete_file(Store *store, History *history, char args[][APP_TOKEN_MAX], int arg_count, char *result) {
    if (arg_count != 1) {
        snprintf(result, APP_LINE_MAX, "ERR PARSE");
        return;
    }
    if (!app_valid_id(args[0])) {
        snprintf(result, APP_LINE_MAX, "ERR ARG");
        return;
    }
    CodeFile *record = app_store_get(store, args[0]);
    if (record == NULL) {
        snprintf(result, APP_LINE_MAX, "ERR NOTFOUND");
        return;
    }
    CodeFile before;
    app_code_copy(&before, record);
    app_store_remove(store, args[0]);
    app_history_record(history, "del", args[0], &before);
    snprintf(result, APP_LINE_MAX, "OK DEL %s", args[0]);
}
