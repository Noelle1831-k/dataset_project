#include "common.h"

typedef struct {
    Registry registry;
    Journal *journal;
} App;

static void app_filter(App *app, const Fields *fields, Reply *reply) {
    const char *optional[] = {"kind", "min", "max", "folder", "sort", "order", "limit"};
    StatusCode code = ops_shape(fields, NULL, 0, optional, 7);
    if (code != ST_OK) {
        reply->status = code;
        return;
    }
    char kind[8] = "all";
    if (fields_has(fields, "kind") && strcmp(fields_get(fields, "kind"), "all") != 0) {
        const char *allowed[] = {"audio", "image", "video"};
        code = lex_parse_enum(fields_get(fields, "kind"), allowed, 3, kind, sizeof(kind));
        if (code != ST_OK) {
            reply->status = code;
            return;
        }
    }
    char folder[MAX_FOLDER + 1] = "all";
    if (fields_has(fields, "folder") && strcmp(fields_get(fields, "folder"), "all") != 0) {
        code = lex_parse_folder(fields_get(fields, "folder"), folder, sizeof(folder));
        if (code != ST_OK) {
            reply->status = code;
            return;
        }
    }
    int64_t minimum = 0;
    int64_t maximum = INT64_C(1000000000);
    if (fields_has(fields, "min")) {
        code = lex_parse_size(fields_get(fields, "min"), &minimum);
        if (code != ST_OK) {
            reply->status = code;
            return;
        }
    }
    if (fields_has(fields, "max")) {
        code = lex_parse_size(fields_get(fields, "max"), &maximum);
        if (code != ST_OK) {
            reply->status = code;
            return;
        }
    }
    if (minimum > maximum) {
        reply->status = ST_VALUE;
        return;
    }
    char sort_key[8] = "id";
    if (fields_has(fields, "sort")) {
        const char *value = fields_get(fields, "sort");
        if (strcmp(value, "id") != 0 && strcmp(value, "name") != 0 &&
            strcmp(value, "size") != 0 && strcmp(value, "kind") != 0) {
            reply->status = ST_VALUE;
            return;
        }
        snprintf(sort_key, sizeof(sort_key), "%s", value);
    }
    char order[8] = "asc";
    if (fields_has(fields, "order")) {
        const char *value = fields_get(fields, "order");
        if (strcmp(value, "asc") != 0 && strcmp(value, "desc") != 0) {
            reply->status = ST_VALUE;
            return;
        }
        snprintf(order, sizeof(order), "%s", value);
    }
    int64_t limit = 20;
    if (fields_has(fields, "limit")) {
        code = lex_parse_int(fields_get(fields, "limit"), 0, 1000, &limit);
        if (code != ST_OK) {
            reply->status = code;
            return;
        }
    }
    MediaFile records[MAX_RECORDS];
    MediaFile rows[MAX_RECORDS];
    int record_count = reg_copy_all(&app->registry, records);
    int shown = 0;
    int total = 0;
    srch_scan(records, record_count, kind, minimum, maximum, folder,
              sort_key, order, (int)limit, rows, &shown, &total);
    srch_render(reply, rows, shown, total);
}

static void app_report(App *app, const Fields *fields, Reply *reply) {
    const char *required[] = {"by"};
    StatusCode code = ops_shape(fields, required, 1, NULL, 0);
    if (code != ST_OK) {
        reply->status = code;
        return;
    }
    const char *by = fields_get(fields, "by");
    if (strcmp(by, "kind") != 0 && strcmp(by, "folder") != 0) {
        reply->status = ST_VALUE;
        return;
    }
    MediaFile records[MAX_RECORDS];
    int record_count = reg_copy_all(&app->registry, records);
    GroupKey keys[MAX_GROUPS];
    int group_count = met_group_keys(records, record_count, by, keys);
    int64_t values[MAX_RECORDS];
    int files = 0;
    int64_t total = 0;
    for (int index = 0; index < group_count; index++) {
        int value_count = met_collect_values(records, record_count, by, keys[index].text, values);
        Stats stats;
        met_summarize(values, value_count, &stats);
        met_format_group(reply, keys[index].text, &stats);
        files += stats.count;
        total += stats.total;
    }
    reply_push(reply, "OK REPORT groups=%d files=%d total=%" PRId64,
               group_count, files, total);
}

static void app_execute(App *app, const char *line, Reply *reply, bool *stop) {
    char tokens[32][MAX_TOKEN];
    int token_count = 0;
    lex_split(line, tokens, 32, &token_count);
    if (token_count == 0) {
        return;
    }
    if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
        *stop = true;
        return;
    }
    bool known = strcmp(tokens[0], "REGISTER") == 0 ||
                 strcmp(tokens[0], "UPDATE") == 0 ||
                 strcmp(tokens[0], "RENAME") == 0 ||
                 strcmp(tokens[0], "REMOVE") == 0 ||
                 strcmp(tokens[0], "FILTER") == 0 ||
                 strcmp(tokens[0], "REPORT") == 0 ||
                 strcmp(tokens[0], "ROLLBACK") == 0;
    if (!known) {
        reply_push(reply, "ERR CMD");
        return;
    }
    Fields fields;
    StatusCode code = lex_parse_fields((const char (*)[MAX_TOKEN])(tokens + 1),
                                       token_count - 1, &fields);
    if (code != ST_OK) {
        reply_push(reply, "ERR %s", lex_status_text(code));
        return;
    }
    if (strcmp(tokens[0], "REGISTER") == 0) {
        ops_register(&app->registry, app->journal, &fields, reply);
    } else if (strcmp(tokens[0], "UPDATE") == 0) {
        ops_update(&app->registry, app->journal, &fields, reply);
    } else if (strcmp(tokens[0], "RENAME") == 0) {
        ops_rename(&app->registry, app->journal, &fields, reply);
    } else if (strcmp(tokens[0], "REMOVE") == 0) {
        ops_remove(&app->registry, app->journal, &fields, reply);
    } else if (strcmp(tokens[0], "FILTER") == 0) {
        app_filter(app, &fields, reply);
    } else if (strcmp(tokens[0], "REPORT") == 0) {
        app_report(app, &fields, reply);
    } else {
        ops_rollback(&app->registry, app->journal, &fields, reply);
    }
    if (reply->status != ST_OK) {
        reply->count = 0;
        reply_push(reply, "ERR %s", lex_status_text(reply->status));
    }
}

int main(void) {
    App app;
    reg_init(&app.registry);
    app.journal = jrn_create();
    if (app.journal == NULL) {
        return 1;
    }
    Reply reply;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        reply_reset(&reply);
        bool stop = false;
        app_execute(&app, line, &reply, &stop);
        for (int index = 0; index < reply.count; index++) {
            printf("%s\n", reply.lines[index]);
        }
        if (stop) {
            break;
        }
    }
    jrn_destroy(app.journal);
    return 0;
}
