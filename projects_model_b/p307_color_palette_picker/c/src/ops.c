#include "common.h"

static void emit_error(Output *out, StatusCode status) {
    out->count = 1;
    snprintf(out->lines[0], OUT_LINE_MAX, "ERR %s", lex_status_code(status));
}

static void create_project(OperationEngine *engine, char args[][32],
                           Output *out) {
    char project_id[17];
    if (!lex_decode_project(args[0], project_id)) {
        emit_error(out, ST_BAD_ID);
        return;
    }
    if (reg_find_project(&engine->registry, project_id) != NULL) {
        emit_error(out, ST_EXISTS);
        return;
    }
    if (reg_at_capacity(&engine->registry)) {
        emit_error(out, ST_CAPACITY);
        return;
    }
    reg_create(&engine->registry, project_id);
    jrn_ensure(&engine->journal, project_id);
    out->count = 1;
    snprintf(out->lines[0], OUT_LINE_MAX, "OK CREATE %s", project_id);
}

static void add_color(OperationEngine *engine, char args[][32], Output *out) {
    char project_id[17];
    char hex[7];
    int64_t weight = 0;
    if (!lex_decode_project(args[0], project_id)) {
        emit_error(out, ST_BAD_ID);
        return;
    }
    Project *project = reg_find_project(&engine->registry, project_id);
    if (project == NULL) {
        emit_error(out, ST_NOT_FOUND);
        return;
    }
    if (!lex_decode_hex(args[1], hex)) {
        emit_error(out, ST_BAD_HEX);
        return;
    }
    if (!lex_decode_uint(args[2], MIN_WEIGHT, MAX_WEIGHT, &weight)) {
        emit_error(out, ST_BAD_WEIGHT);
        return;
    }
    if (reg_find_color(project, hex) != NULL) {
        emit_error(out, ST_EXISTS);
        return;
    }
    if (project->colors.count >= MAX_COLORS) {
        emit_error(out, ST_CAPACITY);
        return;
    }
    Snapshot snap;
    reg_snapshot(project, &snap);
    jrn_push(&engine->journal, project_id, &snap);
    Color color;
    dom_build_color(hex, weight, &color);
    reg_add(&engine->registry, project_id, &color);
    out->count = 1;
    snprintf(out->lines[0], OUT_LINE_MAX, "OK ADD %s %s %" PRId64,
             project_id, hex, weight);
}

static void update_color(OperationEngine *engine, char args[][32], Output *out) {
    char project_id[17];
    char hex[7];
    int64_t weight = 0;
    if (!lex_decode_project(args[0], project_id)) {
        emit_error(out, ST_BAD_ID);
        return;
    }
    Project *project = reg_find_project(&engine->registry, project_id);
    if (project == NULL) {
        emit_error(out, ST_NOT_FOUND);
        return;
    }
    if (!lex_decode_hex(args[1], hex)) {
        emit_error(out, ST_BAD_HEX);
        return;
    }
    if (!lex_decode_uint(args[2], MIN_WEIGHT, MAX_WEIGHT, &weight)) {
        emit_error(out, ST_BAD_WEIGHT);
        return;
    }
    if (reg_find_color(project, hex) == NULL) {
        emit_error(out, ST_NOT_FOUND);
        return;
    }
    Snapshot snap;
    reg_snapshot(project, &snap);
    jrn_push(&engine->journal, project_id, &snap);
    reg_update(&engine->registry, project_id, hex, weight);
    out->count = 1;
    snprintf(out->lines[0], OUT_LINE_MAX, "OK UPDATE %s %s %" PRId64,
             project_id, hex, weight);
}

static void remove_color(OperationEngine *engine, char args[][32], Output *out) {
    char project_id[17];
    char hex[7];
    if (!lex_decode_project(args[0], project_id)) {
        emit_error(out, ST_BAD_ID);
        return;
    }
    Project *project = reg_find_project(&engine->registry, project_id);
    if (project == NULL) {
        emit_error(out, ST_NOT_FOUND);
        return;
    }
    if (!lex_decode_hex(args[1], hex)) {
        emit_error(out, ST_BAD_HEX);
        return;
    }
    if (reg_find_color(project, hex) == NULL) {
        emit_error(out, ST_NOT_FOUND);
        return;
    }
    Snapshot snap;
    reg_snapshot(project, &snap);
    jrn_push(&engine->journal, project_id, &snap);
    reg_remove(&engine->registry, project_id, hex);
    out->count = 1;
    snprintf(out->lines[0], OUT_LINE_MAX, "OK REMOVE %s %s", project_id, hex);
}

static void filter_project(OperationEngine *engine, char args[][32],
                           Output *out) {
    char project_id[17];
    int64_t minimum = 0;
    int64_t bucket = 0;
    if (!lex_decode_project(args[0], project_id)) {
        emit_error(out, ST_BAD_ID);
        return;
    }
    Project *project = reg_find_project(&engine->registry, project_id);
    if (project == NULL) {
        emit_error(out, ST_NOT_FOUND);
        return;
    }
    if (!lex_decode_uint(args[1], 0, MAX_WEIGHT, &minimum)) {
        emit_error(out, ST_BAD_ARG);
        return;
    }
    if (!lex_decode_bucket(args[2], &bucket)) {
        emit_error(out, ST_BAD_BUCKET);
        return;
    }
    ColorList matched;
    srch_filter(&project->colors, minimum, bucket, &matched);
    char body[1024];
    size_t used = 0;
    body[0] = '\0';
    for (int i = 0; i < matched.count; i++) {
        char label[32];
        dom_color_label(&matched.items[i], label, sizeof(label));
        int written = snprintf(body + used, sizeof(body) - used, "%s%s",
                               i == 0 ? "" : ",", label);
        if (written > 0) {
            used += (size_t)written;
        }
    }
    if (matched.count == 0) {
        snprintf(body, sizeof(body), "-");
    }
    char bucket_text[8];
    if (bucket < 0) {
        snprintf(bucket_text, sizeof(bucket_text), "*");
    } else {
        snprintf(bucket_text, sizeof(bucket_text), "%" PRId64, bucket);
    }
    out->count = 1;
    snprintf(out->lines[0], OUT_LINE_MAX, "FILTER %s %d %s %s", project_id,
             matched.count, bucket_text, body);
}

static void palette_project(OperationEngine *engine, char args[][32],
                            Output *out) {
    char project_id[17];
    int64_t count = 0;
    if (!lex_decode_project(args[0], project_id)) {
        emit_error(out, ST_BAD_ID);
        return;
    }
    Project *project = reg_find_project(&engine->registry, project_id);
    if (project == NULL) {
        emit_error(out, ST_NOT_FOUND);
        return;
    }
    if (!lex_decode_uint(args[1], 1, MAX_PALETTE, &count)) {
        emit_error(out, ST_BAD_ARG);
        return;
    }
    ColorList selected;
    srch_top(&project->colors, count, &selected);
    Summary summary = met_rollup(&project->colors);
    out->count = 2;
    met_render_palette(project_id, &selected, out->lines[0], OUT_LINE_MAX);
    met_render_metrics(&summary, out->lines[1], OUT_LINE_MAX);
}

static void rollback_project(OperationEngine *engine, char args[][32],
                             Output *out) {
    char project_id[17];
    int64_t steps = 0;
    if (!lex_decode_project(args[0], project_id)) {
        emit_error(out, ST_BAD_ID);
        return;
    }
    Project *project = reg_find_project(&engine->registry, project_id);
    if (project == NULL) {
        emit_error(out, ST_NOT_FOUND);
        return;
    }
    if (!lex_decode_uint(args[1], 0, 1000, &steps)) {
        emit_error(out, ST_BAD_ARG);
        return;
    }
    Snapshot restored;
    int remaining = 0;
    if (steps == 0) {
        reg_snapshot(project, &restored);
        remaining = jrn_depth(&engine->journal, project_id);
    } else {
        jrn_rewind(&engine->journal, project_id, steps, &restored, &remaining);
        reg_restore(&engine->registry, project_id, &restored);
    }
    out->count = 1;
    snprintf(out->lines[0], OUT_LINE_MAX, "ROLLBACK %s %d %d", project_id,
             restored.count, remaining);
}

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_execute(OperationEngine *engine, const char *command,
                 char args[][32], int argc, Output *out) {
    (void)argc;
    if (strcmp(command, "CREATE") == 0) {
        create_project(engine, args, out);
    } else if (strcmp(command, "ADD") == 0) {
        add_color(engine, args, out);
    } else if (strcmp(command, "UPDATE") == 0) {
        update_color(engine, args, out);
    } else if (strcmp(command, "REMOVE") == 0) {
        remove_color(engine, args, out);
    } else if (strcmp(command, "FILTER") == 0) {
        filter_project(engine, args, out);
    } else if (strcmp(command, "PALETTE") == 0) {
        palette_project(engine, args, out);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        rollback_project(engine, args, out);
    } else {
        emit_error(out, ST_UNKNOWN);
    }
}
