#include "common.h"

static StatusCode fail(OutBuf *out, const char *code) {
    out_add(out, "ERR %s", code);
    return ST_BAD_ARG;
}

static bool record_state(OpsEngine *engine, Snapshot *snapshot,
                         const char *action, OutBuf *out) {
    if (!reg_snapshot(&engine->registry, snapshot)) {
        fail(out, "INTERNAL");
        return false;
    }
    if (!jrn_record(&engine->journal, snapshot, action)) {
        free(snapshot->items);
        snapshot->items = NULL;
        fail(out, "INTERNAL");
        return false;
    }
    return true;
}

static StatusCode register_camera(OpsEngine *engine, int argc, char **argv,
                                  OutBuf *out) {
    char id[SC_ID_SIZE];
    char zone[SC_ZONE_SIZE];
    int64_t priority = 0;
    Snapshot snapshot;
    Camera camera;
    if (argc != 3) {
        return fail(out, "ARG_COUNT");
    }
    if (!lex_clean_id(argv[0], id)) {
        return fail(out, "BAD_ID");
    }
    if (!lex_clean_zone(argv[1], zone)) {
        return fail(out, "BAD_ZONE");
    }
    if (!lex_parse_int(argv[2], &priority)) {
        return fail(out, "BAD_NUMBER");
    }
    if (priority < 1 || priority > 5) {
        return fail(out, "BAD_PRIORITY");
    }
    if (reg_find(&engine->registry, id) != NULL) {
        return fail(out, "DUPLICATE");
    }
    if (!record_state(engine, &snapshot, "REGISTER", out)) {
        return ST_INTERNAL;
    }
    camera = dom_build_camera(id, zone, (int)priority);
    if (!reg_add(&engine->registry, &camera)) {
        return fail(out, "INTERNAL");
    }
    out_add(out, "OK REGISTER id=%s zone=%s priority=%" PRId64, id, zone,
            priority);
    return ST_OK;
}

static StatusCode update_camera(OpsEngine *engine, int argc, char **argv,
                                OutBuf *out) {
    char id[SC_ID_SIZE];
    CameraStatus status;
    int64_t priority = 0;
    Camera *camera = NULL;
    Snapshot snapshot;
    if (argc != 3) {
        return fail(out, "ARG_COUNT");
    }
    if (!lex_clean_id(argv[0], id)) {
        return fail(out, "BAD_ID");
    }
    if (!dom_normalize_status(argv[1], &status)) {
        return fail(out, "BAD_STATUS");
    }
    if (!lex_parse_int(argv[2], &priority)) {
        return fail(out, "BAD_NUMBER");
    }
    if (priority < 1 || priority > 5) {
        return fail(out, "BAD_PRIORITY");
    }
    camera = reg_find(&engine->registry, id);
    if (camera == NULL) {
        return fail(out, "NOT_FOUND");
    }
    if (!record_state(engine, &snapshot, "UPDATE", out)) {
        return ST_INTERNAL;
    }
    camera->status = status;
    camera->priority = (int)priority;
    out_add(out,
            "OK UPDATE id=%s status=%s priority=%" PRId64
            " risk=%" PRId64,
            id, dom_status_text(status), priority, dom_risk(camera));
    return ST_OK;
}

static StatusCode record_event(OpsEngine *engine, int argc, char **argv,
                               OutBuf *out) {
    char id[SC_ID_SIZE];
    int64_t severity = 0;
    int64_t before = 0;
    int64_t after = 0;
    CameraKind kind;
    Camera *camera = NULL;
    Snapshot snapshot;
    if (argc != 3) {
        return fail(out, "ARG_COUNT");
    }
    if (!lex_clean_id(argv[0], id)) {
        return fail(out, "BAD_ID");
    }
    if (!lex_parse_int(argv[1], &severity)) {
        return fail(out, "BAD_NUMBER");
    }
    if (severity < 1 || severity > 5) {
        return fail(out, "BAD_RANGE");
    }
    if (!dom_normalize_kind(argv[2], &kind)) {
        return fail(out, "BAD_KIND");
    }
    camera = reg_find(&engine->registry, id);
    if (camera == NULL) {
        return fail(out, "NOT_FOUND");
    }
    before = dom_risk(camera);
    if (!record_state(engine, &snapshot, "EVENT", out)) {
        return ST_INTERNAL;
    }
    camera->load += dom_event_delta(severity, kind);
    camera->events += 1;
    engine->registry.total_events += 1;
    after = dom_risk(camera);
    if (before < SC_ALERT_LEVEL && after >= SC_ALERT_LEVEL) {
        camera->alerts += 1;
        engine->registry.total_alerts += 1;
    }
    out_add(out,
            "OK EVENT id=%s severity=%" PRId64
            " kind=%s risk=%" PRId64 " alerts=%" PRId64,
            id, severity, dom_kind_text(kind), after, camera->alerts);
    return ST_OK;
}

static StatusCode remove_camera(OpsEngine *engine, int argc, char **argv,
                                OutBuf *out) {
    char id[SC_ID_SIZE];
    Snapshot snapshot;
    if (argc != 1) {
        return fail(out, "ARG_COUNT");
    }
    if (!lex_clean_id(argv[0], id)) {
        return fail(out, "BAD_ID");
    }
    if (reg_find(&engine->registry, id) == NULL) {
        return fail(out, "NOT_FOUND");
    }
    if (!record_state(engine, &snapshot, "REMOVE", out)) {
        return ST_INTERNAL;
    }
    reg_remove(&engine->registry, id);
    out_add(out, "OK REMOVE id=%s", id);
    return ST_OK;
}

static int filter_key(const char *key) {
    if (strcmp(key, "zone") == 0) {
        return 0;
    }
    if (strcmp(key, "status") == 0) {
        return 1;
    }
    if (strcmp(key, "minrisk") == 0) {
        return 2;
    }
    if (strcmp(key, "sort") == 0) {
        return 3;
    }
    if (strcmp(key, "top") == 0) {
        return 4;
    }
    return -1;
}

static StatusCode filter_cameras(OpsEngine *engine, int argc, char **argv,
                                OutBuf *out) {
    char zone[SC_ZONE_SIZE];
    char status[16];
    char sort_mode[10] = "risk";
    char upper[16];
    CameraStatus status_value;
    bool has_zone = false;
    bool has_status = false;
    bool seen[5] = {false, false, false, false, false};
    int64_t min_risk = 0;
    int64_t top = 10;
    int index = 0;
    size_t count = 0;
    Camera *chosen = NULL;
    char buffer[SC_LINE_SIZE];
    for (; index < argc; index += 1) {
        KeyValue pair;
        int key = 0;
        if (!lex_parse_kv(argv[index], &pair)) {
            return fail(out, "BAD_KEY");
        }
        key = filter_key(pair.key);
        if (key < 0 || seen[key]) {
            return fail(out, "BAD_KEY");
        }
        seen[key] = true;
        if (key == 0) {
            if (strcmp(pair.value, "*") != 0) {
                if (!lex_clean_zone(pair.value, zone)) {
                    return fail(out, "BAD_ZONE");
                }
                has_zone = true;
            }
        } else if (key == 1) {
            if (strcmp(pair.value, "*") != 0) {
                if (!dom_normalize_status(pair.value, &status_value)) {
                    return fail(out, "BAD_STATUS");
                }
                snprintf(status, sizeof(status), "%s",
                         dom_status_text(status_value));
                has_status = true;
            }
        } else if (key == 2) {
            if (!lex_parse_int(pair.value, &min_risk)) {
                return fail(out, "BAD_NUMBER");
            }
            if (min_risk < 0 || min_risk > 1000) {
                return fail(out, "BAD_RANGE");
            }
        } else if (key == 3) {
            lex_upper(pair.value, upper, sizeof(upper));
            if (strcmp(upper, "RISK") == 0) {
                snprintf(sort_mode, sizeof(sort_mode), "risk");
            } else if (strcmp(upper, "ID") == 0) {
                snprintf(sort_mode, sizeof(sort_mode), "id");
            } else if (strcmp(upper, "EVENTS") == 0) {
                snprintf(sort_mode, sizeof(sort_mode), "events");
            } else {
                return fail(out, "BAD_SORT");
            }
        } else {
            if (!lex_parse_int(pair.value, &top)) {
                return fail(out, "BAD_NUMBER");
            }
            if (top < 1 || top > 50) {
                return fail(out, "BAD_RANGE");
            }
        }
    }
    count = srch_select(engine->registry.items, engine->registry.count,
                        has_zone ? zone : NULL,
                        has_status ? status : NULL, min_risk, sort_mode,
                        (int)top, &chosen);
    out_add(out, "MATCH count=%zu", count);
    for (index = 0; (size_t)index < count; index += 1) {
        if (met_format_camera(&chosen[index], buffer, sizeof(buffer))) {
            out_add(out, "%s", buffer);
        }
    }
    free(chosen);
    return ST_OK;
}

static StatusCode report_cameras(OpsEngine *engine, int argc, char **argv,
                                 OutBuf *out) {
    char buffer[SC_LINE_SIZE];
    (void)argv;
    if (argc != 0) {
        return fail(out, "ARG_COUNT");
    }
    if (!met_format_report(&engine->registry, buffer, sizeof(buffer))) {
        return fail(out, "INTERNAL");
    }
    out_add(out, "%s", buffer);
    return ST_OK;
}

static StatusCode rollback_state(OpsEngine *engine, int argc, char **argv,
                                 OutBuf *out) {
    int64_t steps = 0;
    int applied = 0;
    if (argc != 1) {
        return fail(out, "ARG_COUNT");
    }
    if (!lex_parse_int(argv[0], &steps)) {
        return fail(out, "BAD_NUMBER");
    }
    if (steps < 1 || steps > 100) {
        return fail(out, "BAD_RANGE");
    }
    if (jrn_depth(&engine->journal) == 0) {
        return fail(out, "EMPTY");
    }
    if (!jrn_can_rollback(&engine->journal, (int)steps)) {
        return fail(out, "RANGE");
    }
    applied = jrn_rollback(&engine->journal, &engine->registry, (int)steps);
    out_add(out, "OK ROLLBACK steps=%d remaining=%zu", applied,
            jrn_depth(&engine->journal));
    return ST_OK;
}

void ops_init(OpsEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(OpsEngine *engine) {
    jrn_free(&engine->journal);
    reg_free(&engine->registry);
}

StatusCode ops_dispatch(OpsEngine *engine, const char *command, int argc,
                        char **argv, OutBuf *out) {
    if (strcmp(command, "REGISTER") == 0) {
        return register_camera(engine, argc, argv, out);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return update_camera(engine, argc, argv, out);
    }
    if (strcmp(command, "EVENT") == 0) {
        return record_event(engine, argc, argv, out);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return remove_camera(engine, argc, argv, out);
    }
    if (strcmp(command, "FILTER") == 0) {
        return filter_cameras(engine, argc, argv, out);
    }
    if (strcmp(command, "REPORT") == 0) {
        return report_cameras(engine, argc, argv, out);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return rollback_state(engine, argc, argv, out);
    }
    return fail(out, "UNKNOWN_COMMAND");
}
