#include "common.h"

typedef struct {
    bool present;
    int64_t value;
    const char *error;
} NumField;

typedef struct {
    bool present;
    int index;
    const char *error;
} StyleField;

typedef struct {
    bool present;
    int64_t values[MAX_NOTES];
    int count;
    const char *error;
} NotesField;

static const char *LOAD_ALLOWED[] = {"id", "key", "style", "level", "notes"};
static const char *HARMONIZE_ALLOWED[] = {"id", "style", "level"};
static const char *UPDATE_ALLOWED[] = {"id", "key", "style", "level", "notes"};
static const char *REMOVE_ALLOWED[] = {"id"};
static const char *ROLLBACK_ALLOWED[] = {"version"};
static const char *FILTER_ALLOWED[] = {"key", "style", "level_min", "level_max", "sort", "top"};
static const char *REPORT_ALLOWED[] = {"id"};

static const char *pick_error(const char *first, const char *second) {
    return first == NULL ? second : first;
}

static NumField read_number(const Parsed *parsed, const char *name,
                            int64_t low, int64_t high, bool required) {
    NumField field = {false, 0, NULL};
    const char *text = lex_get_arg(parsed, name);
    if (text == NULL) {
        if (required) {
            field.error = "SYNTAX";
        }
        return field;
    }
    field.present = true;
    if (lex_uint(text, low, high, &field.value) != ST_OK) {
        field.error = "VALUE";
    }
    return field;
}

static StyleField read_style(const Parsed *parsed, bool required) {
    StyleField field = {false, -1, NULL};
    const char *text = lex_get_arg(parsed, "style");
    if (text == NULL) {
        if (required) {
            field.error = "SYNTAX";
        }
        return field;
    }
    field.present = true;
    field.index = dom_style_index(text);
    if (field.index < 0) {
        field.error = "VALUE";
    }
    return field;
}

static NotesField read_notes(const Parsed *parsed, bool required) {
    NotesField field = {false, {0}, 0, NULL};
    const char *text = lex_get_arg(parsed, "notes");
    if (text == NULL) {
        if (required) {
            field.error = "SYNTAX";
        }
        return field;
    }
    field.present = true;
    if (lex_notes(text, field.values, &field.count) != ST_OK) {
        field.error = "VALUE";
    }
    return field;
}

static int handle_load(Engine *engine, const Parsed *parsed) {
    const char *arg_error = lex_check_args(parsed, LOAD_ALLOWED, 5);
    if (arg_error != NULL) {
        printf("ERR %s\n", arg_error);
        return 0;
    }
    if (!lex_has_arg(parsed, "id") || !lex_has_arg(parsed, "key") ||
        !lex_has_arg(parsed, "style") || !lex_has_arg(parsed, "level") ||
        !lex_has_arg(parsed, "notes")) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    char id[MAX_ID_LEN + 1];
    const char *id_error = lex_id(lex_get_arg(parsed, "id"), id) == ST_OK ? NULL : "VALUE";
    const NumField key = read_number(parsed, "key", 0, 11, true);
    const StyleField style = read_style(parsed, true);
    const NumField level = read_number(parsed, "level", 0, 100, true);
    const NotesField notes = read_notes(parsed, true);
    const char *error = pick_error(id_error, key.error);
    error = pick_error(error, style.error);
    error = pick_error(error, level.error);
    error = pick_error(error, notes.error);
    if (error != NULL) {
        printf("ERR %s\n", error);
        return 0;
    }
    NewTrack spec;
    memset(&spec, 0, sizeof(spec));
    snprintf(spec.id, sizeof(spec.id), "%s", id);
    spec.key = key.value;
    spec.style_index = style.index;
    spec.level = level.value;
    spec.note_count = notes.count;
    memcpy(spec.notes, notes.values, (size_t)notes.count * sizeof(int64_t));
    char out[512];
    ops_load(engine, &spec, out, sizeof(out));
    printf("%s\n", out);
    return 0;
}

static int handle_harmonize(Engine *engine, const Parsed *parsed) {
    const char *arg_error = lex_check_args(parsed, HARMONIZE_ALLOWED, 3);
    if (arg_error != NULL || !lex_has_arg(parsed, "id")) {
        printf("ERR %s\n", arg_error == NULL ? "SYNTAX" : arg_error);
        return 0;
    }
    char id[MAX_ID_LEN + 1];
    const char *id_error = lex_id(lex_get_arg(parsed, "id"), id) == ST_OK ? NULL : "VALUE";
    const NumField level = read_number(parsed, "level", 0, 100, false);
    const StyleField style = read_style(parsed, false);
    const char *error = pick_error(id_error, level.error);
    error = pick_error(error, style.error);
    if (error != NULL) {
        printf("ERR %s\n", error);
        return 0;
    }
    char out[512];
    ops_harmonize(engine, id, level.present, level.value,
                  style.present, style.index, out, sizeof(out));
    printf("%s\n", out);
    return 0;
}

static int handle_update(Engine *engine, const Parsed *parsed) {
    const char *arg_error = lex_check_args(parsed, UPDATE_ALLOWED, 5);
    if (arg_error != NULL || !lex_has_arg(parsed, "id")) {
        printf("ERR %s\n", arg_error == NULL ? "SYNTAX" : arg_error);
        return 0;
    }
    if (!lex_has_arg(parsed, "key") && !lex_has_arg(parsed, "style") &&
        !lex_has_arg(parsed, "level") && !lex_has_arg(parsed, "notes")) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    char id[MAX_ID_LEN + 1];
    const char *id_error = lex_id(lex_get_arg(parsed, "id"), id) == ST_OK ? NULL : "VALUE";
    const NumField key = read_number(parsed, "key", 0, 11, false);
    const StyleField style = read_style(parsed, false);
    const NumField level = read_number(parsed, "level", 0, 100, false);
    const NotesField notes = read_notes(parsed, false);
    const char *error = pick_error(id_error, key.error);
    error = pick_error(error, style.error);
    error = pick_error(error, level.error);
    error = pick_error(error, notes.error);
    if (error != NULL) {
        printf("ERR %s\n", error);
        return 0;
    }
    UpdateSpec spec;
    memset(&spec, 0, sizeof(spec));
    spec.has_key = key.present;
    spec.key = key.value;
    spec.has_style = style.present;
    spec.style_index = style.index;
    spec.has_level = level.present;
    spec.level = level.value;
    spec.has_notes = notes.present;
    spec.note_count = notes.count;
    if (notes.present) {
        memcpy(spec.notes, notes.values, (size_t)notes.count * sizeof(int64_t));
    }
    char out[512];
    ops_update(engine, id, &spec, out, sizeof(out));
    printf("%s\n", out);
    return 0;
}

static int handle_remove(Engine *engine, const Parsed *parsed) {
    const char *arg_error = lex_check_args(parsed, REMOVE_ALLOWED, 1);
    if (arg_error != NULL || !lex_has_arg(parsed, "id")) {
        printf("ERR %s\n", arg_error == NULL ? "SYNTAX" : arg_error);
        return 0;
    }
    char id[MAX_ID_LEN + 1];
    if (lex_id(lex_get_arg(parsed, "id"), id) != ST_OK) {
        printf("ERR VALUE\n");
        return 0;
    }
    char out[512];
    ops_remove(engine, id, out, sizeof(out));
    printf("%s\n", out);
    return 0;
}

static int handle_rollback(Engine *engine, const Parsed *parsed) {
    const char *arg_error = lex_check_args(parsed, ROLLBACK_ALLOWED, 1);
    if (arg_error != NULL || !lex_has_arg(parsed, "version")) {
        printf("ERR %s\n", arg_error == NULL ? "SYNTAX" : arg_error);
        return 0;
    }
    int64_t version = 0;
    if (lex_uint(lex_get_arg(parsed, "version"), 0, 100000, &version) != ST_OK) {
        printf("ERR VALUE\n");
        return 0;
    }
    char out[512];
    ops_rollback(engine, version, out, sizeof(out));
    printf("%s\n", out);
    return 0;
}

static int handle_filter(Engine *engine, const Parsed *parsed) {
    const char *arg_error = lex_check_args(parsed, FILTER_ALLOWED, 6);
    if (arg_error != NULL) {
        printf("ERR %s\n", arg_error);
        return 0;
    }
    const NumField key = read_number(parsed, "key", 0, 11, false);
    const StyleField style = read_style(parsed, false);
    const NumField low = read_number(parsed, "level_min", 0, 100, false);
    const NumField high = read_number(parsed, "level_max", 0, 100, false);
    const NumField top = read_number(parsed, "top", 0, 100, false);
    const char *mode = lex_get_arg(parsed, "sort");
    if (mode == NULL) {
        mode = "id";
    }
    if (strcmp(mode, "id") != 0 && strcmp(mode, "score") != 0 &&
        strcmp(mode, "level") != 0 && strcmp(mode, "key") != 0) {
        printf("ERR VALUE\n");
        return 0;
    }
    const char *error = pick_error(key.error, style.error);
    error = pick_error(error, low.error);
    error = pick_error(error, high.error);
    error = pick_error(error, top.error);
    if (error != NULL) {
        printf("ERR %s\n", error);
        return 0;
    }
    FilterSpec spec;
    memset(&spec, 0, sizeof(spec));
    spec.has_key = key.present;
    spec.key = key.value;
    spec.has_style = style.present;
    spec.style_index = style.index;
    spec.level_min = low.present ? low.value : 0;
    spec.level_max = high.present ? high.value : 100;
    spec.sort_mode = strcmp(mode, "score") == 0 ? 1 : (strcmp(mode, "level") == 0 ? 2 :
                     (strcmp(mode, "key") == 0 ? 3 : 0));
    spec.has_top = top.present;
    spec.top = top.value;
    FilterRows rows;
    const StatusCode status = srch_filter(&engine->registry, &spec, &rows);
    if (status != ST_OK) {
        printf("ERR RANGE\n");
        return 0;
    }
    printf("FILTER count=%zu\n", rows.count);
    char out[512];
    for (size_t i = 0; i < rows.count; ++i) {
        met_track_line(rows.rows[i], out, sizeof(out));
        printf("%s\n", out);
    }
    srch_free(&rows);
    return 0;
}

static int handle_report(Engine *engine, const Parsed *parsed) {
    const char *arg_error = lex_check_args(parsed, REPORT_ALLOWED, 1);
    if (arg_error != NULL) {
        printf("ERR %s\n", arg_error);
        return 0;
    }
    const int64_t version = jrn_version(&engine->journal);
    const char *requested = lex_get_arg(parsed, "id");
    char out[512];
    if (requested == NULL) {
        met_report_global(&engine->registry, version, out, sizeof(out));
        printf("%s\n", out);
        return 0;
    }
    char id[MAX_ID_LEN + 1];
    if (lex_id(requested, id) != ST_OK) {
        printf("ERR VALUE\n");
        return 0;
    }
    Track *track = reg_get(&engine->registry, id);
    if (track == NULL) {
        printf("ERR EMPTY\n");
        return 0;
    }
    met_report_track(track, version, out, sizeof(out));
    printf("%s\n", out);
    return 0;
}

int main(void) {
    Engine engine;
    ops_init(&engine);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        lex_parse_line(line, &parsed);
        if (parsed.command[0] == '\0') {
            continue;
        }
        if (parsed.error != NULL) {
            printf("ERR %s\n", parsed.error);
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.arg_count != 0) {
                printf("ERR SYNTAX\n");
            }
            break;
        }
        if (strcmp(parsed.command, "LOAD") == 0) {
            handle_load(&engine, &parsed);
        } else if (strcmp(parsed.command, "HARMONIZE") == 0) {
            handle_harmonize(&engine, &parsed);
        } else if (strcmp(parsed.command, "UPDATE") == 0) {
            handle_update(&engine, &parsed);
        } else if (strcmp(parsed.command, "REMOVE") == 0) {
            handle_remove(&engine, &parsed);
        } else if (strcmp(parsed.command, "ROLLBACK") == 0) {
            handle_rollback(&engine, &parsed);
        } else if (strcmp(parsed.command, "FILTER") == 0) {
            handle_filter(&engine, &parsed);
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            handle_report(&engine, &parsed);
        } else {
            printf("ERR UNKNOWN\n");
        }
    }
    ops_free(&engine);
    return 0;
}
