#include "common.h"

int main(void) {
    Engine engine;
    OpsResult result;
    ParseResult parsed;
    char line[4096];
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        lex_parse(line, &parsed);
        if (parsed.blank) continue;
        if (parsed.status != ST_OK) {
            printf("ERR %s\n", status_code(parsed.status));
            continue;
        }
        if (parsed.stop) {
            printf("OK BYE\n");
            break;
        }
        ops_execute(&engine, &parsed, &result);
        for (size_t index = 0; index < result.count; ++index) {
            printf("%s\n", result.lines[index]);
        }
    }
    ops_free(&engine);
    return 0;
}
