#include "common.h"

int cli_run(FILE *in, FILE *out) {
    Engine engine;
    Token tok;
    StrList lines;
    char line[1024];
    ops_init(&engine);
    while (fgets(line, sizeof(line), in) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        lex_split(line, &tok);
        if (tok.verb[0] == '\0') {
            continue;
        }
        sl_clear(&lines);
        StatusCode status = ops_handle(&engine, &tok, &lines);
        if (status == ST_STOP) {
            break;
        }
        if (status == ST_OK) {
            for (int i = 0; i < lines.count; ++i) {
                fputs(lines.lines[i], out);
                fputc('\n', out);
            }
        } else {
            fprintf(out, "ERR %s\n", ops_status_name(status));
        }
    }
    fflush(out);
    ops_free(&engine);
    return 0;
}

int main(void) {
    return cli_run(stdin, stdout);
}
