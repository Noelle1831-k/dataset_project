#include "common.h"

static void print_error(StatusCode status, const LexLine *line)
{
    printf("ERR %s", lex_status_name(status));
    if (status == ST_NOT_FOUND || status == ST_CONFLICT) {
        const char *id = lex_value(line, "id");
        if (id != NULL) printf(" id=%s", id);
    } else if (status == ST_RANGE) {
        const char *steps = lex_value(line, "steps");
        if (steps != NULL) printf(" steps=%s", steps);
    }
    printf("\n");
}

static StatusCode handle_command(Engine *engine, const LexLine *line, OutLines *out, bool *keep)
{
    StatusCode status;
    *keep = true;
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        if (line->count != 0) return ST_SYNTAX;
        *keep = false;
        return ST_OK;
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        char id[MAX_ID + 1];
        int notes[MAX_NOTES];
        int count;
        status = lex_require(line, "id", "notes", NULL, NULL, NULL);
        if (status != ST_OK) return status;
        status = lex_id(lex_value(line, "id"), id, sizeof(id));
        if (status != ST_OK) return status;
        status = lex_notes(lex_value(line, "notes"), notes, &count);
        if (status != ST_OK) return status;
        return ops_register(engine, id, notes, count, out);
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        char id[MAX_ID + 1];
        int notes[MAX_NOTES];
        int count;
        status = lex_require(line, "id", "notes", NULL, NULL, NULL);
        if (status != ST_OK) return status;
        status = lex_id(lex_value(line, "id"), id, sizeof(id));
        if (status != ST_OK) return status;
        status = lex_notes(lex_value(line, "notes"), notes, &count);
        if (status != ST_OK) return status;
        return ops_update(engine, id, notes, count, out);
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        char id[MAX_ID + 1];
        status = lex_require(line, "id", NULL, NULL, NULL, NULL);
        if (status != ST_OK) return status;
        status = lex_id(lex_value(line, "id"), id, sizeof(id));
        if (status != ST_OK) return status;
        return ops_remove(engine, id, out);
    }
    if (strcmp(line->command, "ANALYZE") == 0) {
        char id[MAX_ID + 1];
        status = lex_require(line, "id", NULL, NULL, NULL, NULL);
        if (status != ST_OK) return status;
        status = lex_id(lex_value(line, "id"), id, sizeof(id));
        if (status != ST_OK) return status;
        return ops_analyze(engine, id, out);
    }
    if (strcmp(line->command, "FILTER") == 0) {
        bool mode_set = lex_value(line, "mode") != NULL;
        bool tonic_set = lex_value(line, "key") != NULL;
        bool threshold_set = lex_value(line, "min_confidence") != NULL;
        int64_t threshold = 0;
        char mode[8];
        int tonic;
        status = lex_require(line, NULL, NULL, "mode", "key", "min_confidence");
        if (status != ST_OK) return status;
        if (mode_set) {
            status = lex_mode(lex_value(line, "mode"), mode, sizeof(mode));
            if (status != ST_OK) return status;
        }
        if (tonic_set) {
            status = lex_tonic(lex_value(line, "key"), &tonic);
            if (status != ST_OK) return status;
        }
        if (threshold_set) {
            status = lex_int(lex_value(line, "min_confidence"), 0, 10000, &threshold);
            if (status != ST_OK) return status;
        }
        return ops_filter(engine, mode_set, mode, tonic_set, tonic, (int)threshold, out);
    }
    if (strcmp(line->command, "LEADERBOARD") == 0) {
        bool mode_set = lex_value(line, "mode") != NULL;
        int64_t limit = 0;
        char mode[8];
        status = lex_require(line, "n", NULL, "mode", NULL, NULL);
        if (status != ST_OK) return status;
        status = lex_int(lex_value(line, "n"), 1, 20, &limit);
        if (status != ST_OK) return status;
        if (mode_set) {
            status = lex_mode(lex_value(line, "mode"), mode, sizeof(mode));
            if (status != ST_OK) return status;
        }
        return ops_leaderboard(engine, (int)limit, mode_set, mode, out);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        int64_t steps = 0;
        status = lex_require(line, "steps", NULL, NULL, NULL, NULL);
        if (status != ST_OK) return status;
        status = lex_int(lex_value(line, "steps"), 1, 10000, &steps);
        if (status != ST_OK) return status;
        return ops_rollback(engine, (int)steps, out);
    }
    return ST_SYNTAX;
}

int main(void)
{
    static Engine engine;
    char raw[MAX_LINE];
    reg_init(&engine.registry);
    jrn_init(&engine.journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine line;
        OutLines out;
        StatusCode status = lex_tokenize(raw, &line);
        if (status != ST_OK) {
            print_error(status, &line);
            continue;
        }
        if (!line.present) continue;
        out_init(&out);
        bool keep = true;
        status = handle_command(&engine, &line, &out, &keep);
        if (status != ST_OK) {
            print_error(status, &line);
        } else {
            int index;
            for (index = 0; index < out.count; ++index) puts(out.lines[index]);
        }
        if (!keep) break;
    }
    return 0;
}
