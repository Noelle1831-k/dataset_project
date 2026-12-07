#include "common.h"

static void trim_line(char *line) {
    size_t length = strlen(line);
    while (length > 0 && isspace((unsigned char)line[length - 1])) {
        line[length - 1] = '\0';
        length -= 1;
    }
    size_t start = 0;
    while (line[start] != '\0' && isspace((unsigned char)line[start])) start += 1;
    if (start > 0) memmove(line, line + start, strlen(line + start) + 1);
}

int main(void) {
    static Result result;
    static char line[1024];
    Engine engine;
    ops_init(&engine);
    if (engine.reg == NULL) return 0;
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        trim_line(line);
        if (line[0] == '\0') continue;
        Lexed lexed;
        StatusCode status = lex_split(line, &lexed);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
            continue;
        }
        if (strcmp(lexed.command, "EXIT") == 0 || strcmp(lexed.command, "QUIT") == 0) break;
        Pairs pairs;
        status = lex_parse_pairs(&lexed, &pairs);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
            continue;
        }
        ops_execute(&engine, lexed.command, &pairs, &result);
        for (int i = 0; i < result.count; ++i) printf("%s\n", result.text[i]);
    }
    ops_free(&engine);
    return 0;
}
