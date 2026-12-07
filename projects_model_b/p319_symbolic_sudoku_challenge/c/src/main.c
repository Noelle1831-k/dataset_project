#include "common.h"

static StatusCode dispatch(Engine *engine, const Request *request, char *out, size_t cap) {
    if (strcmp(request->command, "INIT") == 0) return ops_init(engine, request, out, cap);
    if (strcmp(request->command, "PLACE") == 0) return ops_place(engine, request, out, cap);
    if (strcmp(request->command, "REMOVE") == 0) return ops_remove(engine, request, out, cap);
    if (strcmp(request->command, "HINT") == 0) return ops_hint(engine, request, out, cap);
    if (strcmp(request->command, "UNDO") == 0) return ops_undo(engine, request, out, cap);
    if (strcmp(request->command, "CHECK") == 0) return ops_check(engine, request, out, cap);
    if (strcmp(request->command, "STATS") == 0) return ops_stats(engine, request, out, cap);
    return ST_UNKNOWN;
}

static int blank_line(const char *line) {
    for (const char *p = line; *p != '\0'; ++p) {
        if (!isspace((unsigned char)*p)) return 0;
    }
    return 1;
}

int main(void) {
    Engine engine;
    char line[LINE_MAX_BYTES];
    ops_engine_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Request request;
        StatusCode code;
        char output[LINE_MAX_BYTES];
        if (blank_line(line)) continue;
        code = lex_parse(line, &request);
        if (code != ST_OK) {
            puts(status_text(code));
            continue;
        }
        if (strcmp(request.command, "QUIT") == 0 || strcmp(request.command, "EXIT") == 0) break;
        code = dispatch(&engine, &request, output, sizeof(output));
        if (code != ST_OK) {
            puts(status_text(code));
            continue;
        }
        puts(output);
    }
    return 0;
}
