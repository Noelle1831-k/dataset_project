#include "common.h"

static void trim_line(char *line)
{
    size_t len = strlen(line);
    while (len > 0 && isspace((unsigned char)line[len - 1])) {
        line[len - 1] = '\0';
        len -= 1;
    }
}

static bool blank_line(const char *line)
{
    for (size_t i = 0; line[i] != '\0'; i += 1) {
        if (!isspace((unsigned char)line[i])) {
            return false;
        }
    }
    return true;
}

static bool terminator(const char *verb)
{
    return strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0;
}

int main(void)
{
    static OpsEngine engine;
    StatusCode status = ops_init(&engine);
    if (status != ST_OK) {
        fprintf(stderr, "ERR INIT\n");
        return 1;
    }
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int ch = 0;
            while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
                /* discard the oversized remainder */
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        trim_line(line);
        if (blank_line(line)) {
            continue;
        }
        ParsedLine parsed;
        status = lex_parse_line(line, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", st_token(status));
            continue;
        }
        if (terminator(parsed.verb)) {
            break;
        }
        status = ops_dispatch(&engine, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", st_token(status));
        }
    }
    ops_free(&engine);
    return 0;
}
