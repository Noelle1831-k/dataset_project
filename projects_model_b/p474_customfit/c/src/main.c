#include "common.h"

int main(void) {
    OperationEngine engine;
    ops_init(&engine);
    if (engine.journal == NULL) return 0;
    char text[1024];
    while (fgets(text, sizeof(text), stdin) != NULL) {
        ParsedLine line;
        lex_parse(text, &line);
        if (line.kind == LK_BLANK) continue;
        if (line.kind == LK_ERROR) {
            printf("ERR %s\n", line.code);
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) break;
        LineSink sink;
        sink.count = 0;
        ops_execute(&engine, &line, &sink);
        for (int i = 0; i < sink.count; ++i) printf("%s\n", sink.lines[i]);
    }
    ops_free(&engine);
    return 0;
}
