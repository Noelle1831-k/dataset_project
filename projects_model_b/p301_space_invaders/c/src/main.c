#include "common.h"

static bool blank_line(const char *line) {
    for (const char *cursor = line; *cursor != '\0'; cursor++) {
        if (!isspace((unsigned char)*cursor)) return false;
    }
    return true;
}

static void lowercase(char *text) {
    for (; *text != '\0'; text++) {
        *text = (char)tolower((unsigned char)*text);
    }
}

static StatusCode route(OperationEngine *engine, const Request *request) {
    if (strcmp(request->command, "INIT") == 0) {
        static const char *keys[] = {"width", "shields"};
        StatusCode status = lex_ensure(request, keys, 2);
        if (status != ST_OK) return status;
        int64_t width = 0;
        int64_t shields = 0;
        status = lex_int(request, "width", 5, 20, &width);
        if (status != ST_OK) return status;
        status = lex_int(request, "shields", 0, 10, &shields);
        if (status != ST_OK) return status;
        return ops_initialize(engine, (int)width, (int)shields);
    }
    if (strcmp(request->command, "SPAWN") == 0) {
        static const char *keys[] = {"kind", "x", "hp"};
        static const char *kinds[] = {"SCOUT", "DRONE", "TANK"};
        StatusCode status = lex_ensure(request, keys, 3);
        if (status != ST_OK) return status;
        char text[MAX_TEXT];
        status = lex_text(request, "kind", kinds, 3, text);
        if (status != ST_OK) return status;
        AlienKind kind;
        if (!dom_kind_parse(text, &kind)) return ST_BAD_ARG;
        int64_t x = 0;
        int64_t hp = 0;
        status = lex_int(request, "x", 0, 999, &x);
        if (status != ST_OK) return status;
        status = lex_int(request, "hp", 1, 5, &hp);
        if (status != ST_OK) return status;
        return ops_spawn(engine, kind, (int)x, (int)hp);
    }
    if (strcmp(request->command, "MOVE") == 0) {
        static const char *keys[] = {"delta"};
        StatusCode status = lex_ensure(request, keys, 1);
        if (status != ST_OK) return status;
        int64_t delta = 0;
        status = lex_int(request, "delta", -3, 3, &delta);
        if (status != ST_OK) return status;
        return ops_move(engine, (int)delta);
    }
    if (strcmp(request->command, "FIRE") == 0) {
        static const char *keys[] = {"id"};
        StatusCode status = lex_ensure(request, keys, 1);
        if (status != ST_OK) return status;
        int64_t aid = 0;
        status = lex_int(request, "id", 1, 9999, &aid);
        if (status != ST_OK) return status;
        return ops_fire(engine, (int)aid);
    }
    if (strcmp(request->command, "STEP") == 0) {
        static const char *keys[] = {"n"};
        StatusCode status = lex_ensure(request, keys, 1);
        if (status != ST_OK) return status;
        int64_t count = 0;
        status = lex_int(request, "n", 1, 20, &count);
        if (status != ST_OK) return status;
        return ops_step(engine, (int)count);
    }
    if (strcmp(request->command, "ROLLBACK") == 0) {
        static const char *keys[] = {"steps"};
        StatusCode status = lex_ensure(request, keys, 1);
        if (status != ST_OK) return status;
        int64_t steps = 0;
        status = lex_int(request, "steps", 1, 20, &steps);
        if (status != ST_OK) return status;
        return ops_rollback(engine, (int)steps);
    }
    if (strcmp(request->command, "REPORT") == 0) {
        static const char *keys[] = {"view", "kind", "n"};
        static const char *views[] = {"STATE", "ROSTER", "STATS", "TOP"};
        static const char *kinds[] = {"SCOUT", "DRONE", "TANK"};
        StatusCode status = lex_ensure(request, keys, 3);
        if (status != ST_OK) return status;
        char view[MAX_TEXT] = "state";
        char kind[MAX_TEXT];
        bool has_kind = false;
        int limit = 5;
        for (int index = 0; index < request->count; index++) {
            if (strcmp(request->keys[index], "view") == 0) {
                status = lex_text(request, "view", views, 4, view);
                if (status != ST_OK) return status;
                lowercase(view);
            } else if (strcmp(request->keys[index], "kind") == 0) {
                status = lex_text(request, "kind", kinds, 3, kind);
                if (status != ST_OK) return status;
                has_kind = true;
            } else if (strcmp(request->keys[index], "n") == 0) {
                int64_t parsed = 0;
                status = lex_int(request, "n", 1, 20, &parsed);
                if (status != ST_OK) return status;
                limit = (int)parsed;
            }
        }
        return ops_report(engine, view, has_kind ? kind : NULL, limit);
    }
    return ST_CMD;
}

int main(void) {
    OperationEngine engine;
    memset(&engine, 0, sizeof(engine));
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (blank_line(line)) continue;
        Request request;
        StatusCode status = lex_decode(line, &request);
        if (status == ST_OK &&
            (strcmp(request.command, "EXIT") == 0 ||
             strcmp(request.command, "QUIT") == 0)) {
            break;
        }
        if (status == ST_OK) status = route(&engine, &request);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
        }
    }
    jrn_free(&engine.journal);
    return 0;
}
